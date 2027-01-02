#include "RadiciCharacter.h"

#include "Radici.h"
#include "RadiciArt.h"
#include "RadiciCharacterEditorState.h"
#include "RadiciPaint.h"

#include "Async/ParallelFor.h"
#include "Materials/MaterialInterface.h"

using namespace RadiciPaint;
using radici::character::Surface;

namespace
{
	constexpr int32 Batch = 512;  // points for one thread to do at a time

	FVector ToVector(const radici::character::Vec3& Point)
	{
		return FVector(Point.x, Point.y, Point.z);
	}

	// The core gives the limbs on its +Y side, which is the right hand side here.
	FVector OnSide(const radici::character::Vec3& Point, int32 Side)
	{
		return FVector(Point.x, Side ? Point.y : -Point.y, Point.z);
	}

	FLinearColor ToColor(const radici::character::LinearColor& Color)
	{
		return FLinearColor(Color.r, Color.g, Color.b);
	}

	// In the materials the alpha says what is loose in the wind and what shines at night. Here nothing is.
	FLinearColor Still(const FLinearColor& Color)
	{
		return FLinearColor(Color.R, Color.G, Color.B, 0.0f);
	}

	template <typename To, typename From>
	TArray<To> Widened(const TArray<From>& Narrow)
	{
		TArray<To> Wide;
		Wide.Reserve(Narrow.Num());
		for (const From& Value : Narrow)
		{
			Wide.Add(To(Value));
		}
		return Wide;
	}

	bool IsLeg(ERadiciBone Bone)
	{
		return Bone == ERadiciBone::ThighL || Bone == ERadiciBone::ThighR || Bone == ERadiciBone::ShinL || Bone == ERadiciBone::ShinR || Bone == ERadiciBone::FootL || Bone == ERadiciBone::FootR;
	}
}

radici::character::ParallelFor RadiciMakeParallelFor()
{
	return [](int ItemCount, const std::function<void(int)>& Work)
	{
		ParallelFor(ItemCount, [&Work](int32 Item) { Work(Item); }, EParallelForFlags::Unbalanced);
	};
}

FRadiciCharacter::FHold FRadiciCharacter::FHold::On(ERadiciBone Bone)
{
	FHold Hold;
	Hold.Bone[0] = static_cast<uint8>(Bone);
	return Hold;
}

int32 FRadiciCharacter::FSheet::Add(const FVector& Point, const FVector& Normal, const FVector& InAlong, const FVector2D& UV, const FLinearColor& Color, const FHold& Hold)
{
	Points.Add(FVector3f(Point));
	Normals.Add(FVector3f(Normal));
	Along.Add(FVector3f(InAlong));
	UVs.Add(FVector2f(UV));
	Paint.Add(Still(Color));
	return Holds.Add(Hold);
}

int32 FRadiciCharacter::FSheet::Grow(int32 Count)
{
	const int32 First = Points.Num(), All = First + Count;
	Points.SetNumUninitialized(All);
	Normals.SetNumUninitialized(All);
	Along.SetNumUninitialized(All);
	UVs.SetNumUninitialized(All);
	Paint.SetNumUninitialized(All);
	Holds.SetNum(All);
	return First;
}

int32 FRadiciCharacter::FSheet::GrowLocks(int32 Count)
{
	const int32 First = Grow(Count * LockPoints);
	Triangles.Reserve(Triangles.Num() + Count * 9);
	for (int32 A = First; A < Points.Num(); A += LockPoints)
	{
		Triangles.Append({A, A + 1, A + 2, A + 1, A + 3, A + 2, A + 2, A + 3, A + 4});
	}
	return First;
}

void FRadiciCharacter::FSheet::Set(int32 Index, const FVector& Point, const FVector& Normal, const FVector& InAlong, const FVector2D& UV, const FLinearColor& Color, const FHold& Hold)
{
	Points[Index] = FVector3f(Point);
	Normals[Index] = FVector3f(Normal);
	Along[Index] = FVector3f(InAlong);
	UVs[Index] = FVector2f(UV);
	Paint[Index] = Still(Color);
	Holds[Index] = Hold;
}

// ---------------------------------------------------------------------------
// From the sliders to the sheets
// ---------------------------------------------------------------------------
bool FRadiciCharacter::BuildSaved(UProceduralMeshComponent& BodyMesh, UProceduralMeshComponent& HeadMesh)
{
	FRadiciCharacterEditorState Saved;
	FString Error;
	if (!Saved.Load(Error))
	{
		UE_LOG(LogRadici, Error, TEXT("The Immortal: %s"), *Error);
		return false;
	}
	Saved.SetCharacterIndex(0);
	FText Ignored;
	Saved.LoadSaved(Ignored);
	Make(Saved.Table(), Saved.CurrentPreset(), FRadiciDetail());
	Fill(BodyMesh, HeadMesh);
	return true;
}

bool FRadiciCharacter::Make(const radici::character::ParamTable& Table, const radici::character::Preset& Preset, const FRadiciDetail& InDetail, const std::atomic<bool>* GiveUp)
{
	const auto Stopped = [GiveUp]() { return GiveUp && GiveUp->load(); };
	Detail = InDetail;
	const radici::character::CharacterDef* Who = Table.character(Preset.character);
	bElf = Who && Who->elf;
	Grime = bElf ? 0.25 : 1.0;

	radici::character::BuildOptions Options;
	Options.cell = Detail.Body;
	Options.head_cell = Detail.Face;
	Options.parallel_for = RadiciMakeParallelFor();
	const radici::character::BodyMesh Built = radici::character::build_body(Table, Preset, Options);
	if (Stopped())
	{
		return false;
	}
	Layout = Built.layout;
	SetJoints();
	Sheets.Reset();
	Sheets.SetNum(SheetCount);
	AddBody(Built);
	ShapeHands();
	Measure();
	if (bElf)
	{
		SewShoes();
		SewDress();
	}
	else
	{
		ShapeFeet();
		SewHides();
	}
	if (Stopped())
	{
		return false;
	}

	radici::character::HairOptions Growing;
	Growing.sparse = Detail.Sparse;
	Growing.parallel_for = Options.parallel_for;
	Growing.clear_of_clothes = [this](radici::character::Vec3 Point)
	{
		const FVector Clear = OverClothes(ToVector(Point));
		return radici::character::Vec3{static_cast<float>(Clear.X), static_cast<float>(Clear.Y), static_cast<float>(Clear.Z)};
	};
	const radici::character::Hair Grown = radici::character::grow_hair(Table, Preset, Growing);
	Comb(Grown);
	if (bElf)
	{
		Adorn(Grown);
	}
	Pack();
	return !Stopped();
}

void FRadiciCharacter::SetJoints()
{
	const radici::character::Joints& J = Layout.joints;
	Tall = FMath::Max(Layout.height, 100.0f);
	FVector Rest[RadiciBoneCount];
	for (FVector& Joint : Rest)
	{
		Joint = ToVector(J.head);
	}
	const auto Place = [&Rest](ERadiciBone Bone, const FVector& Point) { Rest[static_cast<int32>(Bone)] = Point; };
	Place(ERadiciBone::Root, FVector::ZeroVector);
	Place(ERadiciBone::Pelvis, ToVector(J.pelvis));
	Place(ERadiciBone::Spine, ToVector(J.spine));
	Place(ERadiciBone::Chest, ToVector(J.chest));
	Place(ERadiciBone::Neck, ToVector(J.neck));
	Place(ERadiciBone::Head, ToVector(J.head));
	Place(ERadiciBone::UpperArmL, OnSide(J.shoulder, 0));
	Place(ERadiciBone::ForearmL, OnSide(J.elbow, 0));
	Place(ERadiciBone::HandL, OnSide(J.wrist, 0));
	Place(ERadiciBone::ThighL, OnSide(J.hip, 0));
	Place(ERadiciBone::ShinL, OnSide(J.knee, 0));
	Place(ERadiciBone::FootL, OnSide(J.ankle, 0));
	Place(ERadiciBone::UpperArmR, OnSide(J.shoulder, 1));
	Place(ERadiciBone::ForearmR, OnSide(J.elbow, 1));
	Place(ERadiciBone::HandR, OnSide(J.wrist, 1));
	Place(ERadiciBone::ThighR, OnSide(J.hip, 1));
	Place(ERadiciBone::ShinR, OnSide(J.knee, 1));
	Place(ERadiciBone::FootR, OnSide(J.ankle, 1));
	Puppet.SetRest(Rest, Tall, false);

	const double H = Tall;
	const double ShoulderY = J.shoulder.y, HipY = J.hip.y;
	Limbs.Reset();
	Limbs.Add({ERadiciBone::Pelvis, FVector(0.0, -HipY * 0.9, J.pelvis.z), FVector(0.0, HipY * 0.9, J.pelvis.z), 0.066 * H, 0.066 * H});
	Limbs.Add({ERadiciBone::Spine, ToVector(J.spine), ToVector(J.chest), 0.085 * H, 0.085 * H});
	Limbs.Add({ERadiciBone::Chest, FVector(-0.01 * H, -ShoulderY * 0.55, J.shoulder.z - 0.035 * H), FVector(-0.01 * H, ShoulderY * 0.55, J.shoulder.z - 0.035 * H), 0.055 * H, 0.055 * H});
	Limbs.Add({ERadiciBone::Neck, ToVector(J.neck), ToVector(J.head), 0.034 * H, 0.032 * H});
	Limbs.Add({ERadiciBone::Head, ToVector(J.head) + FVector(0.01 * H, 0.0, 0.0), ToVector(J.head) + FVector(0.01 * H, 0.0, 0.07 * H), 0.054 * H, 0.056 * H});
	for (int32 Side = 0; Side < 2; ++Side)
	{
		Limbs.Add({Side ? ERadiciBone::UpperArmR : ERadiciBone::UpperArmL, OnSide(J.shoulder, Side), OnSide(J.elbow, Side), 0.032 * H, 0.025 * H});
		Limbs.Add({Side ? ERadiciBone::ForearmR : ERadiciBone::ForearmL, OnSide(J.elbow, Side), OnSide(J.wrist, Side), 0.025 * H, 0.016 * H});
		Limbs.Add({Side ? ERadiciBone::HandR : ERadiciBone::HandL, OnSide(J.wrist, Side), OnSide(J.fingertips, Side), 0.016 * H, 0.010 * H});
		Limbs.Add({Side ? ERadiciBone::ThighR : ERadiciBone::ThighL, OnSide(J.hip, Side), OnSide(J.knee, Side), 0.050 * H, 0.032 * H});
		Limbs.Add({Side ? ERadiciBone::ShinR : ERadiciBone::ShinL, OnSide(J.knee, Side), OnSide(J.ankle, Side), 0.032 * H, 0.020 * H});
		Limbs.Add({Side ? ERadiciBone::FootR : ERadiciBone::FootL, OnSide(J.ankle, Side), OnSide(J.toes, Side) + FVector(0.0, 0.0, 0.012 * H), 0.024 * H, 0.014 * H});
		Fingertips[Side] = OnSide(J.fingertips, Side);
	}
	Hem = (bElf ? 0.240 : 0.345) * H;
	Belt = FMath::Lerp(static_cast<double>(J.spine.z), static_cast<double>(J.chest.z), 0.12);
	Collar = J.neck.z;
	WrapTop = bElf ? 0.205 * H : 0.0;
	FootLong = (J.toes.x - J.ankle.x) / 0.79;
}

// The nearest bones carry a point; at a joint two of them share it, so it bends without breaking.
FRadiciCharacter::FHold FRadiciCharacter::HoldOf(const FVector& Point, int32 Arm) const
{
	double Away[3] = {1.0e9, 1.0e9, 1.0e9};
	int32 Which[3] = {0, 0, 0};
	for (int32 Index = 0; Index < Limbs.Num(); ++Index)
	{
		const FLimb& Limb = Limbs[Index];
		const FVector Way = Limb.To - Limb.From;
		const double T = FMath::Clamp(FVector::DotProduct(Point - Limb.From, Way) / FMath::Max(Way.SizeSquared(), 1.0), 0.0, 1.0);
		double Distance = FVector::Distance(Point, Limb.From + Way * T) - FMath::Lerp(Limb.ThickFrom, Limb.ThickTo, T);
		// A hand hangs close to the thigh, but it is not part of it, nor the thigh of the hand.
		const int32 OfArm = Limb.Bone >= ERadiciBone::UpperArmL && Limb.Bone <= ERadiciBone::HandL ? 1 : Limb.Bone >= ERadiciBone::UpperArmR && Limb.Bone <= ERadiciBone::HandR ? 2 : 0;
		const bool bUpper = Limb.Bone == ERadiciBone::UpperArmL || Limb.Bone == ERadiciBone::UpperArmR;
		if (Arm ? OfArm != Arm && Limb.Bone != ERadiciBone::Chest : OfArm && !bUpper)
		{
			continue;
		}
		if (IsLeg(Limb.Bone) && Limb.From.Y * Point.Y < 0.0)
		{
			Distance += 3.0 * FMath::Abs(Point.Y);  // a leg does not pull at the other one
		}
		for (int32 Place = 0; Place < 3; ++Place)
		{
			if (Distance < Away[Place])
			{
				for (int32 Next = 2; Next > Place; --Next)
				{
					Away[Next] = Away[Next - 1];
					Which[Next] = Which[Next - 1];
				}
				Away[Place] = Distance;
				Which[Place] = Index;
				break;
			}
		}
	}
	FHold Hold;
	double Sum = 0.0;
	for (int32 Place = 0; Place < 3; ++Place)
	{
		const double Share = FMath::Exp(-FMath::Square((Away[Place] - Away[0]) / (0.012 * Tall)));
		Hold.Bone[Place] = static_cast<uint8>(Limbs[Which[Place]].Bone);
		Hold.Share[Place] = Share > 0.03 ? static_cast<float>(Share) : 0.0f;
		Sum += Hold.Share[Place];
	}
	for (float& Share : Hold.Share)
	{
		Share = static_cast<float>(Share / Sum);
	}
	return Hold;
}

// Which points of the skin are an arm: from the fingers up along the mesh, as far as the armpit.
TArray<uint8> FRadiciCharacter::FindArms(const radici::character::MeshSection& Section) const
{
	const int32 Count = static_cast<int32>(Section.positions.size());
	TArray<uint8> Arms;
	Arms.Init(0, Count);
	if (Section.surface != Surface::Skin)
	{
		return Arms;
	}
	// The neighbors of each point, one list after the other.
	TArray<int32> Start;
	Start.Init(0, Count + 2);
	for (const uint32_t Corner : Section.indices)
	{
		Start[static_cast<int32>(Corner) + 2] += 2;
	}
	for (int32 Index = 2; Index < Start.Num(); ++Index)
	{
		Start[Index] += Start[Index - 1];
	}
	TArray<int32> Near;
	Near.SetNumUninitialized(static_cast<int32>(Section.indices.size()) * 2);
	for (size_t Corner = 0; Corner + 2 < Section.indices.size(); Corner += 3)
	{
		for (size_t Of = 0; Of < 3; ++Of)
		{
			int32& Next = Start[static_cast<int32>(Section.indices[Corner + Of]) + 1];
			Near[Next++] = static_cast<int32>(Section.indices[Corner + (Of + 1) % 3]);
			Near[Next++] = static_cast<int32>(Section.indices[Corner + (Of + 2) % 3]);
		}
	}

	const radici::character::Joints& J = Layout.joints;
	const FVector Shoulder = ToVector(J.shoulder), Elbow = ToVector(J.elbow), Wrist = ToVector(J.wrist), Tip = ToVector(J.fingertips);
	TArray<int32> Next;
	for (int32 Side = 0; Side < 2; ++Side)
	{
		const auto Along = [&](int32 Index)
		{
			const FVector Aside = OnSide(Section.positions[Index], Side);
			const double Down = FVector::DotProduct(Aside - Shoulder, Elbow - Shoulder) / (Elbow - Shoulder).SizeSquared();
			const double Away = FMath::Min3(FMath::PointDistToSegment(Aside, Shoulder, Elbow), FMath::PointDistToSegment(Aside, Elbow, Wrist), FMath::PointDistToSegment(Aside, Wrist, Tip));
			return Down > 0.06 && Away < 0.060 * Tall;
		};
		double Best = 1.0e9;
		int32 First = 0;
		for (int32 Index = 0; Index < Count; ++Index)
		{
			const double Away = FVector::DistSquared(ToVector(Section.positions[Index]), Fingertips[Side]);
			if (Away < Best)
			{
				Best = Away;
				First = Index;
			}
		}
		Next = {First};
		Arms[First] = static_cast<uint8>(Side + 1);
		while (!Next.IsEmpty())
		{
			const int32 Here = Next.Pop(EAllowShrinking::No);
			for (int32 Place = Start[Here]; Place < Start[Here + 1]; ++Place)
			{
				const int32 Other = Near[Place];
				if (!Arms[Other] && Along(Other))
				{
					Arms[Other] = static_cast<uint8>(Side + 1);
					Next.Add(Other);
				}
			}
		}
	}
	return Arms;
}

// The skin that the clothes leave free, and on the way how far the body reaches, all around, for who cuts them.
void FRadiciCharacter::AddBody(const radici::character::BodyMesh& Built)
{
	const radici::character::Joints& J = Layout.joints;
	const double H = Tall;
	const int32 Rows = FMath::CeilToInt32(H / RowSize) + 1;
	Reaches.Init(0.0, Rows * Turns);
	Draped.Init(0.0, Rows * Turns);
	Calves.Init(0.0, 2 * Rows * LegTurns);
	Wrists[0] = Wrists[1] = 0.0;
	const FVector Shoulder = ToVector(J.shoulder), Elbow = ToVector(J.elbow), Wrist = ToVector(J.wrist);
	const FVector HandWay = (ToVector(J.fingertips) - Wrist).GetSafeNormal();
	const double Chin = Layout.height - Layout.head_height;
	// The grain of the skin, in cm: wrapped around the head and the neck, or it would be drawn out into lines on one cheek.
	const FVector Head = ToVector(Layout.head_center);
	const double Around = 0.42 * Layout.head_height;
	const auto GrainAt = [&](const FVector& Point)
	{
		const FVector Off = Point - Head;
		return Point.Z < Collar - 0.03 * H ? FVector2D(Point.Y + Point.X * 0.8, Point.Z)
			: FVector2D(Around * FMath::Abs(FMath::Atan2(Off.Y, Off.X)), Off.Z > 0.0 ? Around * FMath::Atan2(Off.Z, Off.Size2D()) : Off.Z);
	};
	for (const radici::character::MeshSection& Section : Built.sections)
	{
		const int32 Count = static_cast<int32>(Section.positions.size());
		const bool bBody = Section.surface == Surface::Skin || Section.surface == Surface::Cloth || Section.surface == Surface::Lips;
		if (Section.surface == Surface::Skin)
		{
			SkinColor = Coded(ToColor(Section.color));
		}
		const TArray<uint8> Arms = FindArms(Section);
		FSheet& Sheet = Sheets[bBody ? Skin : Eyes];
		const int32 First = Sheet.Grow(Count);
		// The wraps and the shoes are the skin of the legs, a little thicker and painted as hide.
		FSheet& Over = Sheets[Hide];
		const int32 FirstOver = bElf && Section.surface == Surface::Skin ? Over.Grow(Count) : INDEX_NONE;
		TArray<uint8> Hidden, Shod;
		Hidden.Init(0, Count);
		Shod.Init(0, Count);
		ParallelFor(TEXT("Radici.Skin"), Count, Batch, [&](int32 Index)
		{
			const FVector Point = ToVector(Section.positions[Index]), Normal = ToVector(Section.normals[Index]);
			const FVector Along = FVector::CrossProduct(FVector::UpVector, Normal).GetSafeNormal(1e-4, FVector::YAxisVector);
			const FVector2D UV = GrainAt(Point);
			const FLinearColor Color = Coded(ToColor(Section.colors[Index]));
			if (!bBody)
			{
				Sheet.Set(First + Index, Point, Normal, Along, UV / 100.0, Color, FHold::On(ERadiciBone::Head));
				return;
			}
			const FHold Hold = HoldOf(Point, Arms[Index]);
			const ERadiciBone Main = static_cast<ERadiciBone>(Hold.Bone[0]);
			const bool bThigh = Main == ERadiciBone::ThighL || Main == ERadiciBone::ThighR, bArm = Main == ERadiciBone::UpperArmL || Main == ERadiciBone::UpperArmR;
			const bool bTrunk = Main == ERadiciBone::Pelvis || Main == ERadiciBone::Spine || Main == ERadiciBone::Chest;
			const bool bToes = (Main == ERadiciBone::FootL || Main == ERadiciBone::FootR) && Point.X > J.ankle.x + 0.46 * FootLong;
			const FVector Aside(Point.X, FMath::Abs(Point.Y), Point.Z);
			const double DownArm = FVector::DotProduct(Aside - Shoulder, Elbow - Shoulder) / (Elbow - Shoulder).SizeSquared();
			const double PastWrist = FVector::DotProduct(Aside - Wrist, HandWay);
			Hidden[Index] = (bTrunk && (Point.Z < Collar - 0.014 * H || FVector2D(Point).Size() > 0.062 * H)) || (bThigh && Point.Z > Hem + 0.05 * H) || (bArm && DownArm < 0.28) || (Arms[Index] && PastWrist > -2.0) || bToes;

			// Dust on the feet and on the knees, less on the face.
			const double Dusty = FMath::Max(0.45 * Soft(0.075 * H, 0.0, Point.Z), 0.40 * (1.0 - FMath::Min(FMath::Abs(Point.Z - J.knee.z) / (0.035 * H), 1.0)));
			const FLinearColor Here = Weathered(Color, Point, Dusty, Grime * FMath::Lerp(1.0, 0.5, Soft(Chin - 0.03 * H, Chin + 0.01 * H, Point.Z)));
			Sheet.Set(First + Index, Point, Normal, Along, UV / 100.0, Here, Hold);
			if (FirstOver == INDEX_NONE)
			{
				return;
			}
			double Thick = 0.0, Slope = 0.0;
			FLinearColor Cloth = Here;
			Shod[Index] = IsLeg(Main) && !Arms[Index] && Wrapped(Point, Thick, Slope, Cloth);
			Over.Set(FirstOver + Index, Point + Normal * Thick, (Normal - FVector::UpVector * Slope).GetSafeNormal(), Along, UV / 60.0, Cloth, Hold);
		});

		for (int32 Index = 0; bBody && Index < Count; ++Index)
		{
			const FVector Point = ToVector(Section.positions[Index]);
			const ERadiciBone Main = static_cast<ERadiciBone>(Sheet.Holds[First + Index].Bone[0]);
			const bool bArm = Main == ERadiciBone::UpperArmL || Main == ERadiciBone::UpperArmR;
			if (Arms[Index])
			{
				const FVector Aside = FVector(Point.X, FMath::Abs(Point.Y), Point.Z) - Wrist;
				const double PastWrist = FVector::DotProduct(Aside, HandWay);
				double& Thick = Wrists[Arms[Index] - 1];
				Thick = PastWrist > -3.2 && PastWrist < -1.2 ? FMath::Max(Thick, (Aside - HandWay * PastWrist).Size()) : Thick;
			}
			if (Shod[Index])
			{
				const int32 Side = Point.Y > 0.0 ? 1 : 0;
				const FVector2D Off = FVector2D(Point) - FVector2D(ShinAt(Side, Point.Z));
				const int32 Row = FMath::Clamp(FMath::RoundToInt32(Point.Z / RowSize), 0, Rows - 1);
				const int32 Turn = (FMath::RoundToInt32(FMath::Atan2(Off.Y, Off.X) / UE_DOUBLE_TWO_PI * LegTurns) + LegTurns) % LegTurns;
				double& Reach = Calves[(Side * Rows + Row) * LegTurns + Turn];
				Reach = FMath::Max(Reach, Off.Size());
			}
			if (Main == ERadiciBone::Pelvis || Main == ERadiciBone::Spine || Main == ERadiciBone::Chest || Main == ERadiciBone::Neck || Main == ERadiciBone::ThighL || Main == ERadiciBone::ThighR || bArm)
			{
				const int32 Row = FMath::Clamp(FMath::RoundToInt32(Point.Z / RowSize), 0, Rows - 1);
				const int32 Turn = (FMath::RoundToInt32(FMath::Atan2(Point.Y, Point.X) / UE_DOUBLE_TWO_PI * Turns) + Turns) % Turns;
				const double Reach = FVector2D(Point).Size();
				double& Body = Reaches[Row * Turns + Turn];
				double& All = Draped[Row * Turns + Turn];
				Body = bArm ? Body : FMath::Max(Body, Reach);
				All = FMath::Max(All, Reach);
			}
		}
		// The core winds its triangles the other way round.
		for (size_t Corner = 0; Corner + 2 < Section.indices.size(); Corner += 3)
		{
			const int32 A = static_cast<int32>(Section.indices[Corner]), B = static_cast<int32>(Section.indices[Corner + 2]), C = static_cast<int32>(Section.indices[Corner + 1]);
			if (Hidden[A] && Hidden[B] && Hidden[C])
			{
				continue;
			}
			if (Shod[A] || Shod[B] || Shod[C])
			{
				Over.Triangles.Append({FirstOver + A, FirstOver + B, FirstOver + C});
			}
			else
			{
				Sheet.Triangles.Append({First + A, First + B, First + C});
			}
		}
	}
}

// The strands of the core as narrow ribbons. What lies on the shoulders goes with them, the rest with the head.
void FRadiciCharacter::Comb(const radici::character::Hair& Grown)
{
	FSheet& Sheet = Sheets[Hair];
	const int32 First = Sheet.Grow(static_cast<int32>(Grown.points.size()) * 2);
	const double Loose = Collar + 0.050 * Tall, Lies = Collar - 0.030 * Tall;
	ParallelFor(TEXT("Radici.Comb"), static_cast<int32>(Grown.strands.size()), 32, [&](int32 Index)
	{
		const radici::character::Strand& Strand = Grown.strands[Index];
		const radici::character::StrandPoint* Points = &Grown.points[Strand.first];
		const bool bLong = Strand.kind == radici::character::StrandKind::Scalp;
		const bool bFine = Strand.kind == radici::character::StrandKind::Brow || Strand.kind == radici::character::StrandKind::Lash;
		const radici::character::LinearColor& Base = Grown.colors[static_cast<size_t>(Strand.kind)];
		const double Round = bLong ? 0.22 : 0.40;  // together the long ones look like one surface, not like a bundle of cords
		const double Hairs = Strand.width / 0.32;  // the material draws two lines for each of these
		for (int32 Step = 0; Step < Strand.count; ++Step)
		{
			const FVector Point = ToVector(Points[Step].at), Out = ToVector(Points[Step].out);
			const FVector Way = (ToVector(Points[FMath::Min(Step + 1, Strand.count - 1)].at) - ToVector(Points[FMath::Max(Step - 1, 0)].at)).GetSafeNormal(1e-4, -FVector::UpVector);
			const FVector Side = FVector::CrossProduct(Out, Way).GetSafeNormal(1e-4, FVector::YAxisVector);
			const double T = Step / static_cast<double>(Strand.count - 1);
			const double Half = 0.5 * Strand.width * radici::character::strand_taper(static_cast<float>(T));
			FLinearColor Color = Coded(ToColor(Base) * Strand.shade);
			if (!bFine)
			{
				// Darker at the roots, bleached and dusty at the ends.
				Color = Shaded(Mixed(Color, FLinearColor(0.46f, 0.36f, 0.27f), 0.20 * Grime), FMath::Lerp(0.86, 1.16, T));
			}
			FHold Hold = FHold::On(ERadiciBone::Head);
			const double Share = bLong ? Soft(Loose, Lies, Point.Z) : 0.0;
			if (Share > 0.0)
			{
				Hold = MantleHold(Point);
				for (float& Of : Hold.Share)
				{
					Of *= static_cast<float>(Share);
				}
				Hold.Bone[3] = static_cast<uint8>(ERadiciBone::Head);
				Hold.Share[3] = static_cast<float>(1.0 - Share);
			}
			const int32 Here = First + (Strand.first + Step) * 2;
			Sheet.Set(Here, Point - Side * Half, (Out - Side * Round).GetSafeNormal(), Way, FVector2D(0.0, T), Color, Hold);
			Sheet.Set(Here + 1, Point + Side * Half, (Out + Side * Round).GetSafeNormal(), Way, FVector2D(Hairs, T), Color, Hold);
		}
	});
	for (const radici::character::Strand& Strand : Grown.strands)
	{
		for (int32 Step = 0; Step + 1 < Strand.count; ++Step)
		{
			const int32 A = First + (Strand.first + Step) * 2;
			Sheet.Triangles.Append({A, A + 1, A + 2, A + 1, A + 3, A + 2});
		}
	}
}

void FRadiciCharacter::Adorn(const radici::character::Hair& Grown)
{
	const double Size = Layout.head_height / 23.0;
	const FVector Ear = FVector(Layout.head_center.x - 0.5 * Size, Layout.head_center.y + 8.6 * Size, Layout.head_center.z + 4.6 * Size);
	struct FPlace
	{
		double Away = 1.0e9;
		FVector At, Out;
	};
	// The hair nearest to five places in a row, from the temple to the back of the head.
	FPlace Places[5];
	for (const radici::character::Strand& Strand : Grown.strands)
	{
		if (Strand.kind != radici::character::StrandKind::Scalp)
		{
			continue;
		}
		for (int32 Step = 1; Step < Strand.count; ++Step)
		{
			const FVector At = ToVector(Grown.points[Strand.first + Step].at);
			for (int32 Index = 0; Index < UE_ARRAY_COUNT(Places); ++Index)
			{
				const double Along = Index - 2.0;
				const double Away = FVector::DistSquared(At, Ear + FVector(-1.7 * Along, 0.0, 0.5 * Along - 0.35 * Along * Along) * Size);
				if (Away < Places[Index].Away)
				{
					Places[Index] = {Away, At, ToVector(Grown.points[Strand.first + Step].out)};
				}
			}
		}
	}
	FSheet& Sheet = Sheets[Leaf];
	for (int32 Index = 0; Index < UE_ARRAY_COUNT(Places); ++Index)
	{
		const FPlace& Place = Places[Index];
		if (Place.Away > FMath::Square(4.5 * Size))
		{
			continue;  // no hair to put it in
		}
		for (int32 Of = 0; Of < 2; ++Of)
		{
			// Two by two along a twig, pointing back.
			const double Along = Index - 2.0;
			const FVector Back = FVector(-1.0, 0.0, -0.30 * Along + (Of ? 0.85 : -0.75)).GetSafeNormal();
			const FVector Way = (Back - Place.Out * FVector::DotProduct(Back, Place.Out) + Place.Out * 0.22).GetSafeNormal();
			const FVector Side = FVector::CrossProduct(Place.Out, Way).GetSafeNormal(1e-4, FVector::UpVector);
			const double Long = (3.3 + 0.5 * FMath::Sin(Index * 2.3 + Of * 1.7)) * Size, Wide = 0.40 * Long;
			const FLinearColor Green = Mixed(FLinearColor(0.23f, 0.31f, 0.17f), FLinearColor(0.38f, 0.44f, 0.25f), 0.5 + 0.5 * FMath::Sin(Index * 1.9 + Of * 2.6));
			constexpr int32 Steps = 6;
			const int32 First = Sheet.Points.Num();
			for (int32 Step = 0; Step < Steps; ++Step)
			{
				const double T = Step / (Steps - 1.0), Half = 0.5 * Wide * FMath::Pow(FMath::Max(FMath::Sin(UE_DOUBLE_PI * FMath::Pow(T, 0.8)), 0.0), 0.8) + 0.03;
				const FVector Rib = Place.At + Place.Out * (0.45 * Size + 0.5 * Size * T * (1.0 - T)) + Way * Long * T;
				for (int32 Across = -1; Across <= 1; ++Across)
				{
					// Folded a little along the rib.
					const FVector Point = Rib + Side * Half * Across + Place.Out * (Across ? 0.28 * Half : 0.0);
					Sheet.Add(Point, (Place.Out - Side * 0.30 * Across).GetSafeNormal(), Way, FVector2D(0.5 + 0.5 * Across, T), Shaded(Green, Across ? 1.0 + 0.10 * T : 1.22), FHold::On(ERadiciBone::Head));
				}
			}
			for (int32 Step = 0; Step + 1 < Steps; ++Step)
			{
				for (int32 Half = 0; Half < 2; ++Half)
				{
					const int32 A = First + Step * 3 + Half;
					Sheet.Triangles.Append({A, A + 1, A + 3, A + 1, A + 4, A + 3});
				}
			}
		}
	}
}

FRadiciCharacter::FSheet FRadiciCharacter::FSheet::Part(TFunctionRef<bool(const int32* Corners)> Wanted) const
{
	TArray<int32> Kept;
	Kept.Init(INDEX_NONE, Points.Num());
	FSheet Small;
	for (int32 First = 0; First + 2 < Triangles.Num(); First += 3)
	{
		const int32* Corners = &Triangles[First];
		if (!Wanted(Corners))
		{
			continue;
		}
		for (int32 Of = 0; Of < 3; ++Of)
		{
			const int32 Corner = Corners[Of];
			if (Kept[Corner] == INDEX_NONE)
			{
				Kept[Corner] = Small.Points.Add(Points[Corner]);
				Small.Normals.Add(Normals[Corner]);
				Small.Along.Add(Along[Corner]);
				Small.UVs.Add(UVs[Corner]);
				Small.Paint.Add(Paint[Corner]);
				Small.Holds.Add(Holds[Corner]);
			}
			Small.Triangles.Add(Kept[Corner]);
		}
	}
	return Small;
}

// Leaves out the points that nothing uses, and puts aside what only goes with the head.
void FRadiciCharacter::Pack()
{
	const TArray<FSheet> Whole = MoveTemp(Sheets);
	Sheets.Reset();
	Sheets.SetNum(Whole.Num());
	HeadSheets.Reset();
	HeadSheets.SetNum(Whole.Num());
	ParallelFor(Whole.Num() * 2, [this, &Whole](int32 Index)
	{
		const FSheet& From = Whole[Index / 2];
		const bool bHead = Index % 2 == 1;
		const auto WithHead = [&From](int32 Corner)
		{
			float Share = 0.0f;
			for (int32 Carrier = 0; Carrier < 4; ++Carrier)
			{
				Share += From.Holds[Corner].Bone[Carrier] == static_cast<uint8>(ERadiciBone::Head) ? From.Holds[Corner].Share[Carrier] : 0.0f;
			}
			return Share > 0.999f;
		};
		FSheet& To = (bHead ? HeadSheets : Sheets)[Index / 2];
		To = From.Part([&WithHead, bHead](const int32* Corners) { return (WithHead(Corners[0]) && WithHead(Corners[1]) && WithHead(Corners[2])) == bHead; });
		if (!bHead)
		{
			To.ShownPoints.SetNum(To.Points.Num());
			To.ShownNormals.SetNum(To.Points.Num());
			To.ShownAlong.Init(FProcMeshTangent(FVector::XAxisVector, false), To.Points.Num());
		}
	}, EParallelForFlags::Unbalanced);
}

int32 FRadiciCharacter::CountTriangles() const
{
	int32 Sum = 0;
	for (const TArray<FSheet>* Of : {&Sheets, &HeadSheets})
	{
		for (const FSheet& Sheet : *Of)
		{
			Sum += Sheet.Triangles.Num() / 3;
		}
	}
	return Sum;
}

// ---------------------------------------------------------------------------
// On the stage
// ---------------------------------------------------------------------------
void FRadiciCharacter::Pose()
{
	struct FTurn
	{
		FVector3f X, Y, Z, Place;
	};
	FTurn Bones[RadiciBoneCount];
	for (int32 Bone = 0; Bone < RadiciBoneCount; ++Bone)
	{
		const FTransform& Move = Puppet.Move(Bone);
		const FQuat4f Turn(Move.GetRotation());
		Bones[Bone] = {Turn.GetAxisX(), Turn.GetAxisY(), Turn.GetAxisZ(), FVector3f(Move.GetTranslation())};
	}
	for (FSheet& Sheet : Sheets)
	{
		ParallelFor(TEXT("Radici.Pose"), Sheet.Points.Num(), Batch, [&Sheet, &Bones](int32 Point)
		{
			const FHold& Hold = Sheet.Holds[Point];
			FTurn Here = {FVector3f::ZeroVector, FVector3f::ZeroVector, FVector3f::ZeroVector, FVector3f::ZeroVector};
			for (int32 Carrier = 0; Carrier < 4; ++Carrier)
			{
				if (Hold.Share[Carrier] > 0.0f)
				{
					const FTurn& Of = Bones[Hold.Bone[Carrier]];
					Here.X += Of.X * Hold.Share[Carrier];
					Here.Y += Of.Y * Hold.Share[Carrier];
					Here.Z += Of.Z * Hold.Share[Carrier];
					Here.Place += Of.Place * Hold.Share[Carrier];
				}
			}
			const auto Turned = [&Here](const FVector3f& Way) { return Here.X * Way.X + Here.Y * Way.Y + Here.Z * Way.Z; };
			Sheet.ShownPoints[Point] = FVector(Turned(Sheet.Points[Point]) + Here.Place);
			Sheet.ShownNormals[Point] = FVector(Turned(Sheet.Normals[Point]).GetSafeNormal());
			Sheet.ShownAlong[Point].TangentX = FVector(Turned(Sheet.Along[Point]).GetSafeNormal());
		});
	}
}

void FRadiciCharacter::Fill(UProceduralMeshComponent& BodyMesh, UProceduralMeshComponent& HeadMesh)
{
	static const TCHAR* const Materials[] = {TEXT("MI_Skin"), TEXT("M_Eye"), TEXT("MI_Hair"), TEXT("MI_Hide"), TEXT("MI_Fur"), TEXT("MI_Bone"), TEXT("MI_Leaf")};
	static_assert(UE_ARRAY_COUNT(Materials) == SheetCount);
	Pose();
	BodyMesh.ClearAllMeshSections();
	HeadMesh.ClearAllMeshSections();
	for (int32 Index = 0; Index < SheetCount; ++Index)
	{
		const FSheet &Bending = Sheets[Index], &Head = HeadSheets[Index];
		if (!Bending.Triangles.IsEmpty())
		{
			BodyMesh.CreateMeshSection_LinearColor(Index, Bending.ShownPoints, Bending.Triangles, Bending.ShownNormals, Widened<FVector2D>(Bending.UVs), Bending.Paint, Bending.ShownAlong, false, false);
			BodyMesh.SetMaterial(Index, RadiciArt::Material(Materials[Index]));
		}
		if (!Head.Triangles.IsEmpty())
		{
			TArray<FProcMeshTangent> Tangents;
			Tangents.Reserve(Head.Along.Num());
			for (const FVector3f& Way : Head.Along)
			{
				Tangents.Add(FProcMeshTangent(FVector(Way), false));
			}
			HeadMesh.CreateMeshSection_LinearColor(Index, Widened<FVector>(Head.Points), Head.Triangles, Widened<FVector>(Head.Normals), Widened<FVector2D>(Head.UVs), Head.Paint, Tangents, false, false);
			HeadMesh.SetMaterial(Index, RadiciArt::Material(Materials[Index]));
		}
	}
	HeadMesh.SetRelativeTransform(Puppet.Move(ERadiciBone::Head));
}

void FRadiciCharacter::Show(UProceduralMeshComponent& BodyMesh, UProceduralMeshComponent& HeadMesh)
{
	HeadMesh.SetRelativeTransform(Puppet.Move(ERadiciBone::Head));
	Pose();
	const TArray<FVector2D> SameUVs;
	const TArray<FLinearColor> SamePaint;
	for (int32 Index = 0; Index < Sheets.Num(); ++Index)
	{
		const FSheet& Sheet = Sheets[Index];
		if (!Sheet.Triangles.IsEmpty())
		{
			BodyMesh.UpdateMeshSection_LinearColor(Index, Sheet.ShownPoints, Sheet.ShownNormals, SameUVs, SamePaint, Sheet.ShownAlong, false);
		}
	}
}

FVector FRadiciCharacter::Palm(int32 Side) const
{
	const ERadiciBone Hand = Side ? ERadiciBone::HandR : ERadiciBone::HandL, Fore = Side ? ERadiciBone::ForearmR : ERadiciBone::ForearmL;
	const FVector Wrist = Puppet.RestJoint(Hand);
	return Puppet.Move(Hand).TransformPosition(Wrist + (Wrist - Puppet.RestJoint(Fore)).GetSafeNormal() * Tall * 0.045);
}

// ---------------------------------------------------------------------------
// Ways to make a surface
// ---------------------------------------------------------------------------
void FRadiciCharacter::Weave(FSheet& Sheet, const FWeave& How) const
{
	const int32 Columns = How.Columns + (How.bRound ? 1 : 0);  // the seam is there twice, for the texture
	// A cord or a finger is done before other threads have started.
	const EParallelForFlags Threads = How.Rows * How.Columns < 1000 ? EParallelForFlags::ForceSingleThread : EParallelForFlags::None;
	TArray<FVector> Grid;
	Grid.SetNumUninitialized(How.Rows * How.Columns);
	ParallelFor(How.Rows, [&](int32 Row)
	{
		for (int32 Column = 0; Column < How.Columns; ++Column)
		{
			Grid[Row * How.Columns + Column] = How.Point(Row, Column);
		}
	}, Threads);
	const auto At = [&](int32 Row, int32 Column) -> const FVector&
	{
		const int32 Safe = How.bRound ? (Column + How.Columns) % How.Columns : FMath::Clamp(Column, 0, How.Columns - 1);
		return Grid[FMath::Clamp(Row, 0, How.Rows - 1) * How.Columns + Safe];
	};
	TArray<double> Down;  // from the first row to each point, along the surface
	Down.Init(0.0, How.Rows * Columns);
	for (int32 Index = Columns; Index < Down.Num(); ++Index)
	{
		const int32 Row = Index / Columns, Column = Index % Columns;
		Down[Index] = Down[Index - Columns] + FVector::Distance(At(Row, Column), At(Row - 1, Column));
	}
	for (int32 Face = 0; Face < (How.bInside ? 2 : 1); ++Face)
	{
		const int32 First = Sheet.Grow(How.Rows * Columns);
		ParallelFor(How.Rows, [&](int32 Row)
		{
			double Across = 0.0;
			for (int32 Column = 0; Column < Columns; ++Column)
			{
				const FVector& Point = At(Row, Column);
				const FVector Side = At(Row, Column + 1) - At(Row, Column - 1), Fall = At(Row + 1, Column) - At(Row - 1, Column);
				const FVector Out = FVector::CrossProduct(Fall, Side).GetSafeNormal(1e-8, FVector::UpVector) * (Face ? -1.0 : 1.0);
				const int32 Index = Row * Columns + Column;
				const FLinearColor Color = How.Paint(Point, Row, Column % How.Columns);
				Sheet.Set(First + Index, Face ? Point + Out * 0.25 : Point, Out, Side.GetSafeNormal(1e-8, FVector::YAxisVector), FVector2D(Across, Down[Index]) / How.Tile, Face ? Shaded(Color, 0.45) : Color, How.Hold(Point));
				Across += FVector::Distance(Point, At(Row, Column + 1));
			}
		}, Threads);
		for (int32 Row = 0; Row + 1 < How.Rows; ++Row)
		{
			for (int32 Column = 0; Column + 1 < Columns; ++Column)
			{
				const int32 A = First + Row * Columns + Column, B = A + 1, C = A + Columns, D = C + 1;
				if (Face)
				{
					Sheet.Triangles.Append({A, C, B, B, C, D});
				}
				else
				{
					Sheet.Triangles.Append({A, B, C, B, D, C});
				}
			}
		}
	}
}

void FRadiciCharacter::Cord(FSheet& Sheet, const TArray<FVector>& Line, double Thick, bool bRound, TFunctionRef<FLinearColor(int32 Step)> Paint, TFunction<FHold(const FVector&)> Hold) const
{
	const int32 Count = Line.Num(), Rows = Count + (bRound ? 1 : 0);
	const auto At = [&](int32 Step) { return Line[bRound ? (Step + Count) % Count : FMath::Clamp(Step, 0, Count - 1)]; };
	// Around the line, carried along it without a twist.
	TArray<FVector> E1, E2;
	FVector Before = FVector(0.3, 0.2, 1.0);
	for (int32 Row = 0; Row < Rows; ++Row)
	{
		const FVector Way = (At(Row + 1) - At(Row - 1)).GetSafeNormal(1e-8, FVector::UpVector);
		Before = (Before - Way * FVector::DotProduct(Before, Way)).GetSafeNormal(1e-6, FVector::XAxisVector);
		E1.Add(Before);
		E2.Add(FVector::CrossProduct(Before, Way));
	}
	FWeave Tube;
	Tube.Rows = Rows;
	Tube.Columns = 6;
	Tube.Tile = 24.0;
	Tube.Point = [&](int32 Row, int32 Column)
	{
		const double Ring = Column / 6.0 * UE_DOUBLE_TWO_PI;
		// The ends of an open cord are closed.
		const double Half = !bRound && (Row == 0 || Row == Count - 1) ? 0.02 : Thick * 0.5;
		return At(Row) + (E1[Row] * FMath::Cos(Ring) + E2[Row] * FMath::Sin(Ring)) * Half;
	};
	Tube.Paint = [&Paint](const FVector&, int32 Row, int32) { return Paint(Row); };
	Tube.Hold = MoveTemp(Hold);
	Weave(Sheet, Tube);
}

void FRadiciCharacter::Bead(FSheet& Sheet, const FVector& Middle, const FVector& Way, double Long, double Thick, const FLinearColor& Color, const FHold& Hold) const
{
	const FVector E1 = FVector::CrossProduct(Way, FMath::Abs(Way.Z) > 0.9 ? FVector::XAxisVector : FVector::UpVector).GetSafeNormal(), E2 = FVector::CrossProduct(E1, Way);
	FWeave Ball;
	Ball.Rows = 7;
	Ball.Columns = 8;
	Ball.Tile = 12.0;
	Ball.Point = [&](int32 Row, int32 Column)
	{
		const double Up = UE_DOUBLE_PI * Row / 6.0, Ring = Column / 8.0 * UE_DOUBLE_TWO_PI;
		return Middle - Way * Long * 0.5 * FMath::Cos(Up) + (E1 * FMath::Cos(Ring) + E2 * FMath::Sin(Ring)) * Thick * 0.5 * FMath::Max(FMath::Sin(Up), 0.02);
	};
	Ball.Paint = [&Color](const FVector& Point, int32 Row, int32) { return Shaded(Color, (Row == 0 || Row == 6 ? 0.7 : 1.0) + 0.25 * Cloudy(Point, 0.9)); };
	Ball.Hold = [&Hold](const FVector&) { return Hold; };
	Weave(Sheet, Ball);
}

// One pointed lock of hair or fur: a narrow strip that leaves the surface and bends down with its weight.
void FRadiciCharacter::Lock(FSheet& Sheet, int32 First, const FVector& Root, const FVector& Way, const FVector& Out, double Long, double Wide, const FLinearColor& Dark, const FLinearColor& Light, const FHold& Hold) const
{
	const FVector Side = FVector::CrossProduct(Out, Way).GetSafeNormal(1e-8, FVector::YAxisVector);
	const double Hairs = Wide / 0.60;  // the material draws two lines for each of these
	for (int32 Step = 0; Step < 3; ++Step)
	{
		const double T = Step / 2.0;
		const FVector Middle = Root + Way * Long * T - FVector::UpVector * Long * 0.14 * T * T;
		const FVector Normal = (Out + Way * 0.35 * T).GetSafeNormal();
		const FLinearColor Color = Mixed(Dark, Light, T);
		const double Half = Wide * 0.5 * (1.0 - 0.35 * T);
		const int32 Here = First + Step * 2;
		if (Step < 2)
		{
			Sheet.Set(Here, Middle - Side * Half, (Normal - Side * 0.4).GetSafeNormal(), Way, FVector2D(0.0, T), Color, Hold);
			Sheet.Set(Here + 1, Middle + Side * Half, (Normal + Side * 0.4).GetSafeNormal(), Way, FVector2D(Hairs, T), Color, Hold);
		}
		else
		{
			Sheet.Set(Here, Middle, Normal, Way, FVector2D(0.5 * Hairs, T), Color, Hold);
		}
	}
}
