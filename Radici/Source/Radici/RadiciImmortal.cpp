#include "RadiciImmortal.h"

#include "Radici.h"
#include "RadiciArt.h"
#include "RadiciBodyMesh.h"
#include "RadiciCharacterEditorState.h"

#include "Async/ParallelFor.h"

using radici::character::Surface;

namespace
{
	enum ESheet { Skin, Eyes, Hair, Hide, Fur, SheetCount };

	constexpr int32 Turns = 72;          // angles around the body
	constexpr double RowSize = 1.5;      // cm of height
	constexpr double Cell = 0.9;         // cm, of the body's own mesh

	// The same colors as the people of the band.
	const FLinearColor HideColor(0.49f, 0.345f, 0.23f), HidePale(0.63f, 0.49f, 0.35f), HideDark(0.27f, 0.185f, 0.125f);
	const FLinearColor FurDark(0.33f, 0.25f, 0.18f), FurLight(0.68f, 0.56f, 0.42f);
	const FLinearColor Dirt(0.27f, 0.21f, 0.155f);

	// Paint is stored as the eye sees it, not as light adds up.
	FLinearColor Coded(const FLinearColor& Light)
	{
		return FLinearColor(FMath::Pow(FMath::Max(Light.R, 0.0f), 1.0f / 2.2f), FMath::Pow(FMath::Max(Light.G, 0.0f), 1.0f / 2.2f), FMath::Pow(FMath::Max(Light.B, 0.0f), 1.0f / 2.2f));
	}

	FLinearColor Mixed(const FLinearColor& A, const FLinearColor& B, double T)
	{
		return FMath::Lerp(A, B, static_cast<float>(FMath::Clamp(T, 0.0, 1.0)));
	}

	FLinearColor Shaded(const FLinearColor& Color, double By)
	{
		const float Amount = static_cast<float>(By);
		return FLinearColor(Color.R * Amount, Color.G * Amount, Color.B * Amount);
	}

	double Cloudy(const FVector& Point, double Size)
	{
		return FMath::PerlinNoise3D(Point / Size);
	}

	double Soft(double From, double To, double X)
	{
		return From < To ? FMath::SmoothStep(From, To, X) : 1.0 - FMath::SmoothStep(To, From, X);
	}

	FVector ToVector(const radici::character::Vec3& Point)
	{
		return FVector(Point.x, Point.y, Point.z);
	}

	// Outdoors for a long time.
	FLinearColor Weathered(const FLinearColor& Color, const FVector& Point, double Dusty)
	{
		return Mixed(Shaded(Color, 0.92 + 0.20 * Cloudy(Point, 9.0)), Dirt, FMath::Max(Dusty * (0.55 + 0.9 * Cloudy(Point, 3.5)), 0.12 + 0.35 * Cloudy(Point, 13.0)));
	}

	double TurnAngle(double Column)
	{
		return Column * UE_DOUBLE_TWO_PI / Turns;
	}
}

int32 FRadiciImmortal::FSheet::Add(const FVector& Point, const FVector& Normal, const FVector& InAlong, const FVector2D& UV, const FLinearColor& Color, const FHold& Hold)
{
	Points.Add(FVector3f(Point));
	Normals.Add(FVector3f(Normal));
	Along.Add(FVector3f(InAlong));
	UVs.Add(UV);
	Paint.Add(Color);
	return Holds.Add(Hold);
}

// The nearest bones carry a point; at a joint two of them share it, so it bends without breaking.
FRadiciImmortal::FHold FRadiciImmortal::HoldOf(const FVector& Point, int32 Arm) const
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
		const bool bLeg = Limb.Bone == ERadiciBone::ThighL || Limb.Bone == ERadiciBone::ThighR || Limb.Bone == ERadiciBone::ShinL || Limb.Bone == ERadiciBone::ShinR || Limb.Bone == ERadiciBone::FootL || Limb.Bone == ERadiciBone::FootR;
		if (bLeg && Limb.From.Y * Point.Y < 0.0)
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

// The tunic hangs from the chest; below the belt the legs push it forward and back.
FRadiciImmortal::FHold FRadiciImmortal::TunicHold(const FVector& Point) const
{
	FHold Hold;
	const double Hip = Puppet.RestJoint(ERadiciBone::ThighL).Z;
	if (Point.Z > Belt)
	{
		const double Up = Soft(Belt + 0.02 * Tall, Puppet.RestJoint(ERadiciBone::Chest).Z + 0.03 * Tall, Point.Z);
		Hold.Bone[0] = static_cast<uint8>(ERadiciBone::Spine);
		Hold.Bone[1] = static_cast<uint8>(ERadiciBone::Chest);
		Hold.Share[0] = static_cast<float>(1.0 - Up);
		Hold.Share[1] = static_cast<float>(Up);
		return Hold;
	}
	const double Down = Soft(Belt, Hip + 0.03 * Tall, Point.Z);
	const double Leg = 0.94 * Soft(Hip + 0.035 * Tall, FMath::Lerp(Hip, Hem, 0.8), Point.Z);
	const double Right = Soft(-0.05 * Tall, 0.05 * Tall, Point.Y);
	Hold.Bone[0] = static_cast<uint8>(ERadiciBone::Spine);
	Hold.Bone[1] = static_cast<uint8>(ERadiciBone::Pelvis);
	Hold.Bone[2] = static_cast<uint8>(ERadiciBone::ThighL);
	Hold.Bone[3] = static_cast<uint8>(ERadiciBone::ThighR);
	Hold.Share[0] = static_cast<float>((1.0 - Down) * (1.0 - Leg));
	Hold.Share[1] = static_cast<float>(Down * (1.0 - Leg));
	Hold.Share[2] = static_cast<float>(Leg * (1.0 - Right));
	Hold.Share[3] = static_cast<float>(Leg * Right);
	return Hold;
}

// The fur lies on the chest and the back; at the sides the arms carry it.
FRadiciImmortal::FHold FRadiciImmortal::MantleHold(const FVector& Point) const
{
	FHold Hold;
	const double Side = Soft(0.070 * Tall, 0.150 * Tall, FMath::Abs(Point.Y)) * Soft(Collar - 0.01 * Tall, Collar - 0.10 * Tall, Point.Z) * 0.86;
	const double Neck = 0.30 * Soft(0.070 * Tall, 0.035 * Tall, FVector2D(Point).Size());
	Hold.Bone[0] = static_cast<uint8>(ERadiciBone::Chest);
	Hold.Bone[1] = static_cast<uint8>(Point.Y < 0.0 ? ERadiciBone::UpperArmL : ERadiciBone::UpperArmR);
	Hold.Bone[2] = static_cast<uint8>(ERadiciBone::Neck);
	Hold.Share[1] = static_cast<float>(Side);
	Hold.Share[2] = static_cast<float>(Neck * (1.0 - Side));
	Hold.Share[0] = 1.0f - Hold.Share[1] - Hold.Share[2];
	return Hold;
}

void FRadiciImmortal::Weave(FSheet& Sheet, const FWeave& How) const
{
	const int32 Columns = How.Columns + (How.bRound ? 1 : 0);  // the seam is there twice, for the texture
	TArray<FVector> Grid;
	Grid.SetNumUninitialized(How.Rows * How.Columns);
	for (int32 Row = 0; Row < How.Rows; ++Row)
	{
		for (int32 Column = 0; Column < How.Columns; ++Column)
		{
			Grid[Row * How.Columns + Column] = How.Point(Row, Column);
		}
	}
	const auto At = [&](int32 Row, int32 Column) -> const FVector&
	{
		const int32 Safe = How.bRound ? (Column + How.Columns) % How.Columns : FMath::Clamp(Column, 0, How.Columns - 1);
		return Grid[FMath::Clamp(Row, 0, How.Rows - 1) * How.Columns + Safe];
	};
	for (int32 Face = 0; Face < (How.bInside ? 2 : 1); ++Face)
	{
		const int32 First = Sheet.Points.Num();
		TArray<double> Down;
		Down.Init(0.0, Columns);
		for (int32 Row = 0; Row < How.Rows; ++Row)
		{
			double Across = 0.0;
			for (int32 Column = 0; Column < Columns; ++Column)
			{
				const FVector& Point = At(Row, Column);
				const FVector Side = At(Row, Column + 1) - At(Row, Column - 1), Fall = At(Row + 1, Column) - At(Row - 1, Column);
				const FVector Out = FVector::CrossProduct(Fall, Side).GetSafeNormal(1e-8, FVector::UpVector) * (Face ? -1.0 : 1.0);
				if (Row > 0)
				{
					Down[Column] += FVector::Distance(Point, At(Row - 1, Column));
				}
				const FLinearColor Color = How.Paint(Point, Row, Column % How.Columns);
				Sheet.Add(Face ? Point + Out * 0.25 : Point, Out, Side.GetSafeNormal(1e-8, FVector::YAxisVector), FVector2D(Across, Down[Column]) / How.Tile, Face ? Shaded(Color, 0.45) : Color, How.Hold(Point));
				Across += FVector::Distance(Point, At(Row, Column + 1));
			}
		}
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

// One pointed lock of hair or fur: a narrow strip that leaves the surface and bends down with its weight.
void FRadiciImmortal::Lock(FSheet& Sheet, const FVector& Root, const FVector& Way, const FVector& Out, double Long, double Wide, const FLinearColor& Dark, const FLinearColor& Light, const FHold& Hold) const
{
	const FVector Side = FVector::CrossProduct(Out, Way).GetSafeNormal(1e-8, FVector::YAxisVector);
	const int32 First = Sheet.Points.Num();
	for (int32 Step = 0; Step < 3; ++Step)
	{
		const double T = Step / 2.0;
		const FVector Middle = Root + Way * Long * T - FVector::UpVector * Long * 0.14 * T * T;
		const FVector Normal = (Out + Way * 0.35 * T).GetSafeNormal();
		const FLinearColor Color = Mixed(Dark, Light, T);
		const double Half = Wide * 0.5 * (1.0 - 0.35 * T);
		if (Step < 2)
		{
			Sheet.Add(Middle - Side * Half, (Normal - Side * 0.4).GetSafeNormal(), Way, FVector2D(0.0, T), Color, Hold);
			Sheet.Add(Middle + Side * Half, (Normal + Side * 0.4).GetSafeNormal(), Way, FVector2D(1.0, T), Color, Hold);
		}
		else
		{
			Sheet.Add(Middle, Normal, Way, FVector2D(0.5, T), Color, Hold);
		}
	}
	Sheet.Triangles.Append({First, First + 1, First + 2, First + 1, First + 3, First + 2, First + 2, First + 3, First + 4});
}

bool FRadiciImmortal::Build(UProceduralMeshComponent& Target)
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
	radici::character::BuildOptions Options;
	Options.cell = static_cast<float>(Cell);
	Options.parallel_for = RadiciMakeParallelFor();
	const radici::character::BodyMesh Built = radici::character::build_body(Saved.Table(), Saved.CurrentPreset(), Options);
	const radici::character::Joints& J = Built.layout.joints;
	Tall = FMath::Max(Built.layout.height, 100.0f);

	// The core gives the limbs on its +Y side, which is the right hand side here.
	const auto Right = [](const radici::character::Vec3& Point) { return ToVector(Point); };
	const auto Left = [](const radici::character::Vec3& Point) { return FVector(Point.x, -Point.y, Point.z); };
	FVector Rest[RadiciBoneCount];
	for (FVector& Joint : Rest)
	{
		Joint = ToVector(J.head);
	}
	const auto Place = [&Rest](ERadiciBone Bone, const FVector& Point) { Rest[static_cast<int32>(Bone)] = Point; };
	Place(ERadiciBone::Root, FVector::ZeroVector);
	Place(ERadiciBone::Pelvis, Right(J.pelvis));
	Place(ERadiciBone::Spine, Right(J.spine));
	Place(ERadiciBone::Chest, Right(J.chest));
	Place(ERadiciBone::Neck, Right(J.neck));
	Place(ERadiciBone::Head, Right(J.head));
	Place(ERadiciBone::UpperArmL, Left(J.shoulder));
	Place(ERadiciBone::ForearmL, Left(J.elbow));
	Place(ERadiciBone::HandL, Left(J.wrist));
	Place(ERadiciBone::ThighL, Left(J.hip));
	Place(ERadiciBone::ShinL, Left(J.knee));
	Place(ERadiciBone::FootL, Left(J.ankle));
	Place(ERadiciBone::UpperArmR, Right(J.shoulder));
	Place(ERadiciBone::ForearmR, Right(J.elbow));
	Place(ERadiciBone::HandR, Right(J.wrist));
	Place(ERadiciBone::ThighR, Right(J.hip));
	Place(ERadiciBone::ShinR, Right(J.knee));
	Place(ERadiciBone::FootR, Right(J.ankle));
	Puppet.SetRest(Rest, Tall, false);

	const double H = Tall;
	const double ShoulderY = J.shoulder.y, HipY = J.hip.y;
	Limbs.Reset();
	Limbs.Add({ERadiciBone::Pelvis, FVector(0.0, -HipY * 0.9, J.pelvis.z), FVector(0.0, HipY * 0.9, J.pelvis.z), 0.066 * H, 0.066 * H});
	Limbs.Add({ERadiciBone::Spine, Right(J.spine), Right(J.chest), 0.085 * H, 0.085 * H});
	Limbs.Add({ERadiciBone::Chest, FVector(-0.01 * H, -ShoulderY * 0.55, J.shoulder.z - 0.035 * H), FVector(-0.01 * H, ShoulderY * 0.55, J.shoulder.z - 0.035 * H), 0.055 * H, 0.055 * H});
	Limbs.Add({ERadiciBone::Neck, Right(J.neck), Right(J.head), 0.034 * H, 0.032 * H});
	Limbs.Add({ERadiciBone::Head, Right(J.head) + FVector(0.01 * H, 0.0, 0.0), Right(J.head) + FVector(0.01 * H, 0.0, 0.07 * H), 0.054 * H, 0.056 * H});
	for (int32 Side = 0; Side < 2; ++Side)
	{
		const auto On = [&](const radici::character::Vec3& Point) { return Side ? Right(Point) : Left(Point); };
		Limbs.Add({Side ? ERadiciBone::UpperArmR : ERadiciBone::UpperArmL, On(J.shoulder), On(J.elbow), 0.032 * H, 0.025 * H});
		Limbs.Add({Side ? ERadiciBone::ForearmR : ERadiciBone::ForearmL, On(J.elbow), On(J.wrist), 0.025 * H, 0.016 * H});
		Limbs.Add({Side ? ERadiciBone::HandR : ERadiciBone::HandL, On(J.wrist), On(J.fingertips), 0.016 * H, 0.010 * H});
		Limbs.Add({Side ? ERadiciBone::ThighR : ERadiciBone::ThighL, On(J.hip), On(J.knee), 0.050 * H, 0.032 * H});
		Limbs.Add({Side ? ERadiciBone::ShinR : ERadiciBone::ShinL, On(J.knee), On(J.ankle), 0.032 * H, 0.020 * H});
		Limbs.Add({Side ? ERadiciBone::FootR : ERadiciBone::FootL, On(J.ankle), On(J.toes) + FVector(0.0, 0.0, 0.012 * H), 0.024 * H, 0.014 * H});
	}
	Hem = 0.345 * H;
	Belt = FMath::Lerp(static_cast<double>(J.spine.z), static_cast<double>(J.chest.z), 0.12);
	Collar = J.neck.z;
	Fingertips[0] = Left(J.fingertips);
	Fingertips[1] = Right(J.fingertips);
	FootLong = (J.toes.x - J.ankle.x) / 0.79;

	Sheets.Reset();
	Sheets.SetNum(SheetCount);
	static const TCHAR* const Materials[] = {TEXT("MI_Skin"), TEXT("M_Eye"), TEXT("MI_Hair"), TEXT("MI_Hide"), TEXT("MI_Fur")};
	for (int32 Index = 0; Index < SheetCount; ++Index)
	{
		Sheets[Index].Material = Materials[Index];
	}

	// How far the body reaches at each height, all around: first alone, then with the arms.
	const int32 Rows = FMath::CeilToInt32(H / RowSize) + 1;
	Around.Init(0.0, Rows * Turns);
	Draped.Init(0.0, Rows * Turns);
	TArray<FVector> Scalp, Outwards;
	FLinearColor HairColor(0.05f, 0.03f, 0.02f), SkinColor(0.6f, 0.45f, 0.35f);
	FBox Mouth(ForceInit);
	const FVector Shoulder = Right(J.shoulder), Elbow = Right(J.elbow), Wrist = Right(J.wrist);
	// Which points of the skin are an arm: from the fingers up along the mesh, as far as the armpit.
	const auto FindArms = [&](const radici::character::MeshSection& Section)
	{
		const int32 Count = static_cast<int32>(Section.positions.size());
		TArray<uint8> Arms;
		Arms.Init(0, Count);
		if (Section.surface != Surface::Skin)
		{
			return Arms;
		}
		TArray<int32> Next;  // neighbors of each point, as a list of pairs sorted by the first
		TArray<FIntPoint> Pairs;
		for (size_t Corner = 0; Corner + 2 < Section.indices.size(); Corner += 3)
		{
			const int32 A = static_cast<int32>(Section.indices[Corner]), B = static_cast<int32>(Section.indices[Corner + 1]), C = static_cast<int32>(Section.indices[Corner + 2]);
			Pairs.Append({FIntPoint(A, B), FIntPoint(B, C), FIntPoint(C, A), FIntPoint(B, A), FIntPoint(C, B), FIntPoint(A, C)});
		}
		Pairs.Sort([](const FIntPoint& A, const FIntPoint& B) { return A.X < B.X; });
		TArray<int32> First;
		First.Init(Pairs.Num(), Count + 1);
		for (int32 Index = Pairs.Num() - 1; Index >= 0; --Index)
		{
			First[Pairs[Index].X] = Index;
		}
		for (int32 Side = 0; Side < 2; ++Side)
		{
			const auto Along = [&](int32 Index)
			{
				const FVector Point = ToVector(Section.positions[Index]);
				const FVector Aside(Point.X, Side ? Point.Y : -Point.Y, Point.Z);
				const double Down = FVector::DotProduct(Aside - Shoulder, Elbow - Shoulder) / (Elbow - Shoulder).SizeSquared();
				const double Away = FMath::Min3(FMath::PointDistToSegment(Aside, Shoulder, Elbow), FMath::PointDistToSegment(Aside, Elbow, Wrist), FMath::PointDistToSegment(Aside, Wrist, Right(J.fingertips)));
				return Down > 0.06 && Away < 0.060 * H;
			};
			double Best = 1.0e9;
			int32 Start = 0;
			for (int32 Index = 0; Index < Count; ++Index)
			{
				const double Away = FVector::DistSquared(ToVector(Section.positions[Index]), Fingertips[Side]);
				if (Away < Best)
				{
					Best = Away;
					Start = Index;
				}
			}
			Next = {Start};
			Arms[Start] = static_cast<uint8>(Side + 1);
			while (!Next.IsEmpty())
			{
				const int32 Here = Next.Pop(EAllowShrinking::No);
				for (int32 Pair = First[Here]; Pair < Pairs.Num() && Pairs[Pair].X == Here; ++Pair)
				{
					const int32 Other = Pairs[Pair].Y;
					if (!Arms[Other] && Along(Other))
					{
						Arms[Other] = static_cast<uint8>(Side + 1);
						Next.Add(Other);
					}
				}
			}
		}
		return Arms;
	};
	for (const radici::character::MeshSection& Section : Built.sections)
	{
		const int32 Count = static_cast<int32>(Section.positions.size());
		const FLinearColor Color = Coded(FLinearColor(Section.color.r, Section.color.g, Section.color.b));
		const bool bBody = Section.surface == Surface::Skin || Section.surface == Surface::Cloth || Section.surface == Surface::Lips;
		FSheet& Sheet = Sheets[bBody ? Skin : Section.surface == Surface::Hair ? Hair : Eyes];
		if (Section.surface == Surface::Skin)
		{
			SkinColor = Color;
		}
		const TArray<uint8> Arms = FindArms(Section);
		TArray<FHold> Holds;
		Holds.SetNum(Count);
		ParallelFor(Count, [&](int32 Index) { Holds[Index] = HoldOf(ToVector(Section.positions[Index]), Arms[Index]); });
		for (int32 Index = 0; Section.surface == Surface::Lips && Index < Count; ++Index)
		{
			Mouth += ToVector(Section.positions[Index]);
		}

		TArray<bool> Hidden;
		Hidden.Init(false, Count);
		for (int32 Index = 0; bBody && Index < Count; ++Index)
		{
			const FVector Point = ToVector(Section.positions[Index]);
			const ERadiciBone Main = static_cast<ERadiciBone>(Holds[Index].Bone[0]);
			const bool bLeg = Main == ERadiciBone::ThighL || Main == ERadiciBone::ThighR, bArm = Main == ERadiciBone::UpperArmL || Main == ERadiciBone::UpperArmR;
			const bool bTrunk = Main == ERadiciBone::Pelvis || Main == ERadiciBone::Spine || Main == ERadiciBone::Chest;
			const bool bToes = (Main == ERadiciBone::FootL || Main == ERadiciBone::FootR) && Point.X > J.ankle.x + 0.46 * FootLong;
			const FVector Aside(Point.X, FMath::Abs(Point.Y), Point.Z);
			const double DownArm = FVector::DotProduct(Aside - Shoulder, Elbow - Shoulder) / (Elbow - Shoulder).SizeSquared();
			const double PastWrist = FVector::DotProduct(Aside - Wrist, (Right(J.fingertips) - Wrist).GetSafeNormal());
			Hidden[Index] = (bTrunk && (Point.Z < Collar - 0.014 * H || FVector2D(Point).Size() > 0.062 * H)) || (bLeg && Point.Z > Hem + 0.05 * H) || (bArm && DownArm < 0.28) || (Arms[Index] && PastWrist > -2.0) || bToes;
			if (!bTrunk && !bLeg && !bArm && Main != ERadiciBone::Neck)
			{
				continue;
			}
			const int32 Row = FMath::Clamp(FMath::RoundToInt32(Point.Z / RowSize), 0, Rows - 1);
			const int32 Turn = (FMath::RoundToInt32(FMath::Atan2(Point.Y, Point.X) / UE_DOUBLE_TWO_PI * Turns) + Turns) % Turns;
			const double Reach = FVector2D(Point).Size();
			double& Body = Around[Row * Turns + Turn];
			double& All = Draped[Row * Turns + Turn];
			Body = bArm ? Body : FMath::Max(Body, Reach);
			All = FMath::Max(All, Reach);
		}

		const int32 First = Sheet.Points.Num();
		for (int32 Index = 0; Index < Count; ++Index)
		{
			const FVector Point = ToVector(Section.positions[Index]), Normal = ToVector(Section.normals[Index]);
			FLinearColor Here = Color;
			if (Section.surface == Surface::Skin || Section.surface == Surface::Cloth)
			{
				// Dust on the feet and on the knees.
				Here = Weathered(Color, Point, FMath::Max(0.45 * Soft(0.075 * H, 0.0, Point.Z), 0.40 * (1.0 - FMath::Min(FMath::Abs(Point.Z - J.knee.z) / (0.035 * H), 1.0))));
			}
			Here.A = 0.0f;  // what is loose in the wind, and what shines at night: nothing
			Sheet.Add(Point, Normal, FVector::CrossProduct(FVector::UpVector, Normal).GetSafeNormal(1e-4, FVector::YAxisVector), FVector2D(Point.Y + Point.X * 0.8, Point.Z) / 100.0, Here, Holds[Index]);
		}
		for (size_t Corner = 0; Corner + 2 < Section.indices.size(); Corner += 3)
		{
			const int32 A = static_cast<int32>(Section.indices[Corner]), B = static_cast<int32>(Section.indices[Corner + 2]), C = static_cast<int32>(Section.indices[Corner + 1]);
			if (!(Hidden[A] && Hidden[B] && Hidden[C]))
			{
				Sheet.Triangles.Append({First + A, First + B, First + C});
			}
		}
		if (Section.surface == Surface::Hair)
		{
			HairColor = Color;
			for (int32 Index = 0; Index < Count; ++Index)
			{
				Scalp.Add(ToVector(Section.positions[Index]));
				Outwards.Add(ToVector(Section.normals[Index]));
			}
		}
	}

	FRandomStream Random(77);
	ShapeHands(SkinColor);
	ShapeFeet(SkinColor);
	Sew(Random);
	Comb(Scalp, Outwards, HairColor, ToVector(Built.layout.eye_left), Mouth, Random);

	Target.ClearAllMeshSections();
	for (int32 Index = 0; Index < SheetCount; ++Index)
	{
		FSheet& Sheet = Sheets[Index];
		// Leave out the points nothing uses any more.
		TArray<int32> Kept;
		Kept.Init(INDEX_NONE, Sheet.Points.Num());
		FSheet Small;
		Small.Material = Sheet.Material;
		for (const int32 Corner : Sheet.Triangles)
		{
			if (Kept[Corner] == INDEX_NONE)
			{
				Kept[Corner] = Small.Add(FVector(Sheet.Points[Corner]), FVector(Sheet.Normals[Corner]), FVector(Sheet.Along[Corner]), Sheet.UVs[Corner], Sheet.Paint[Corner], Sheet.Holds[Corner]);
			}
			Small.Triangles.Add(Kept[Corner]);
		}
		Small.ShownPoints.SetNum(Small.Points.Num());
		Small.ShownNormals.SetNum(Small.Points.Num());
		Small.ShownAlong.SetNum(Small.Points.Num());
		for (int32 Point = 0; Point < Small.Points.Num(); ++Point)
		{
			Small.ShownPoints[Point] = FVector(Small.Points[Point]);
			Small.ShownNormals[Point] = FVector(Small.Normals[Point]);
			Small.ShownAlong[Point] = FProcMeshTangent(FVector(Small.Along[Point]), false);
		}
		Target.CreateMeshSection_LinearColor(Index, Small.ShownPoints, Small.Triangles, Small.ShownNormals, Small.UVs, Small.Paint, Small.ShownAlong, false, false);
		Target.SetMaterial(Index, RadiciArt::Material(Small.Material));
		Sheet = MoveTemp(Small);
	}
	return true;
}

// Hands with fingers: the core's are still two rounded boxes. Relaxed, half closed, a little dirty.
void FRadiciImmortal::ShapeHands(const FLinearColor& Color)
{
	for (int32 Side = 0; Side < 2; ++Side)
	{
		const ERadiciBone Bone = Side ? ERadiciBone::HandR : ERadiciBone::HandL;
		const FVector Wrist = Puppet.RestJoint(Bone);
		const double Long = FVector::Distance(Fingertips[Side], Wrist);
		const FVector Down = (Fingertips[Side] - Wrist) / Long;
		const FVector Fore = (FVector::XAxisVector - Down * Down.X).GetSafeNormal();           // where the thumb is
		const FVector Inside = (FVector(0.0, Side ? -1.0 : 1.0, 0.0) - Down * Down.Y * (Side ? -1.0 : 1.0)).GetSafeNormal();  // the palm
		const FVector Palm = (Inside - Fore * FVector::DotProduct(Inside, Fore)).GetSafeNormal();

		FWeave Part;
		Part.Tile = 100.0;
		Part.Hold = [this, Side](const FVector& Point) { return HoldOf(Point, Side + 1); };
		Part.Paint = [&](const FVector& Point, int32, int32)
		{
			// At the wrist the same color as the arm.
			const double Past = FVector::DotProduct(Point - Wrist, Down);
			const double Dusty = 0.30 + 0.9 * Cloudy(Point, 3.0) + 0.28 * Soft(0.55 * Long, Long, Past);
			return Mixed(Weathered(Color, Point, 0.0), Mixed(Shaded(Color, 0.95 + 0.25 * Cloudy(Point, 2.2)), Dirt, Dusty * 0.55), Soft(0.05 * Long, 0.50 * Long, Past));
		};
		Part.Rows = 15;
		Part.Columns = 16;
		Part.Point = [&](int32 Row, int32 Column)
		{
			const double T = Row / 14.0;
			const double Ring = Column / 16.0 * UE_DOUBLE_TWO_PI;
			const double Close = T > 0.88 ? FMath::Sqrt(FMath::Max(1.0 - FMath::Square((T - 0.88) / 0.12), 0.0)) : 1.0;
			// It starts inside the arm, covers the edge of its skin, then opens into the palm.
			const double Cuff = 0.016 * FMath::Exp(-FMath::Square((T - 0.20) / 0.10));
			const double Wide = (FMath::Lerp(0.112, 0.212, Soft(0.22, 0.70, T)) + Cuff) * Close, Thick = (FMath::Lerp(0.112, 0.078, Soft(0.22, 0.62, T)) + Cuff) * Close;
			const double Around = FMath::Cos(Ring), Across = FMath::Sin(Ring);
			const auto Square = [](double X) { return FMath::Sign(X) * FMath::Pow(FMath::Abs(X), 0.82); };
			const FVector E2 = FVector::CrossProduct(Fore, Down);
			return Wrist + Down * Long * FMath::Lerp(-0.25, 0.545, T) + Fore * Long * (Wide * Square(Around) + 0.012 * T) + E2 * Long * Thick * Square(Across);
		};
		Weave(Sheets[Skin], Part);

		struct FFinger
		{
			double From, Aside, Long, Thick, Spread, Curl;
		};
		static const FFinger Fingers[] = {{0.475, 0.150, 0.44, 0.050, 5.0, 30.0}, {0.495, 0.050, 0.50, 0.052, 1.0, 36.0}, {0.480, -0.050, 0.46, 0.049, -3.0, 42.0}, {0.440, -0.142, 0.37, 0.043, -8.0, 48.0}, {0.100, 0.125, 0.47, 0.066, 38.0, 20.0}};
		for (int32 Index = 0; Index < 5; ++Index)
		{
			const FFinger& Finger = Fingers[Index];
			const bool bThumb = Index == 4;
			const FVector Out = (Down * FMath::Cos(FMath::DegreesToRadians(Finger.Spread)) + Fore * FMath::Sin(FMath::DegreesToRadians(Finger.Spread)) + Palm * (bThumb ? 0.42 : 0.0)).GetSafeNormal();
			const FVector In = (Palm - Out * FVector::DotProduct(Palm, Out)).GetSafeNormal();
			constexpr int32 Steps = 11;
			FVector Middle[Steps], Way[Steps];
			FVector At = Wrist + Down * Long * Finger.From + Fore * Long * Finger.Aside;
			for (int32 Step = 0; Step < Steps; ++Step)
			{
				const double T = Step / (Steps - 1.0);
				// Bent at the knuckles more than in between.
				const double Bend = FMath::DegreesToRadians(Finger.Curl) * (0.25 * Soft(0.0, 0.2, T) + 0.75 * Soft(0.34, 0.50, T) + 0.50 * Soft(0.66, 0.80, T));
				Way[Step] = Out * FMath::Cos(Bend) + In * FMath::Sin(Bend);
				Middle[Step] = At;
				At += Way[Step] * Long * Finger.Long / (Steps - 1.0);
			}
			Part.Rows = Steps;
			Part.Columns = 10;
			Part.Point = [&](int32 Row, int32 Column)
			{
				const double T = Row / (Steps - 1.0), Ring = Column / 10.0 * UE_DOUBLE_TWO_PI;
				const double Knuckles = 0.07 * (FMath::Exp(-FMath::Square((T - 0.42) / 0.07)) + FMath::Exp(-FMath::Square((T - 0.73) / 0.06)));
				const double Tip = T > 0.84 ? FMath::Sqrt(FMath::Max(1.0 - FMath::Square((T - 0.84) / 0.16), 0.0)) : 1.0;
				const double Thick = Long * Finger.Thick * (1.0 - 0.26 * T + Knuckles) * Tip;
				const FVector E1 = FVector::CrossProduct(Way[Row], FVector::CrossProduct(In, Way[Row])).GetSafeNormal();
				const FVector E2 = FVector::CrossProduct(E1, Way[Row]);
				return Middle[Row] + (E1 * FMath::Cos(Ring) * 0.94 + E2 * FMath::Sin(Ring)) * Thick;
			};
			const auto Plain = Part.Paint;
			Part.Paint = [&](const FVector& Point, int32 Row, int32 Column)
			{
				// Nails, on the back of the last joint.
				const bool bNail = (Row == Steps - 2 || Row == Steps - 3) && Column >= 4 && Column <= 6;
				return bNail ? Mixed(Color, FLinearColor(0.80f, 0.70f, 0.60f), 0.5) : Plain(Point, Row, Column);
			};
			Part.Hold = [this, Bone](const FVector&)
			{
				FHold Hold;
				Hold.Bone[0] = static_cast<uint8>(Bone);
				return Hold;
			};
			Weave(Sheets[Skin], Part);
			Part.Paint = Plain;
		}
	}
}

// The front of the feet, with toes: the core's feet end in a point.
void FRadiciImmortal::ShapeFeet(const FLinearColor& Color)
{
	const double H = Tall;
	for (int32 Side = 0; Side < 2; ++Side)
	{
		const ERadiciBone Bone = Side ? ERadiciBone::FootR : ERadiciBone::FootL;
		const FVector Ankle = Puppet.RestJoint(Bone);
		const double Inner = Side ? -1.0 : 1.0;  // towards the other foot, where the big toe is
		const double Wide = 0.030 * H;

		FWeave Part;
		Part.Tile = 100.0;
		Part.Hold = [Bone](const FVector&)
		{
			FHold Hold;
			Hold.Bone[0] = static_cast<uint8>(Bone);
			return Hold;
		};
		Part.Paint = [&](const FVector& Point, int32, int32) { return Weathered(Color, Point, 0.45 * Soft(0.075 * H, 0.0, Point.Z)); };
		Part.Rows = 13;
		Part.Columns = 20;
		Part.Point = [&](int32 Row, int32 Column)
		{
			// It starts inside the foot, covers the edge of its skin, then widens to the ball of the foot.
			const double T = Row / 12.0, Ring = Column / 20.0 * UE_DOUBLE_TWO_PI;
			const double Close = T > 0.78 ? FMath::Sqrt(FMath::Max(1.0 - FMath::Square((T - 0.78) / 0.22), 0.0)) : 1.0;
			const double Half = FMath::Lerp(FMath::Lerp(0.0250, 0.0280, Soft(0.05, 0.34, T)), 0.0300, Soft(0.34, 0.75, T)) * H * FMath::Lerp(1.0, Close, 0.8);
			const double Top = FMath::Lerp(FMath::Lerp(0.0225, 0.0262, Soft(0.05, 0.34, T)), 0.0165, Soft(0.34, 0.90, T)) * H;
			const double Up = FMath::Cos(Ring), Aside = FMath::Sin(Ring);
			const double Flat = FMath::Sign(Up) * FMath::Pow(FMath::Abs(Up), 0.75);
			const double Ahead = FootLong * (FMath::Lerp(0.34, 0.64, T) + 0.035 * T * Aside * Inner);
			return FVector(Ankle.X + Ahead, Ankle.Y + Half * Aside, 0.05 + Top * (0.5 + 0.5 * Flat * Close));
		};
		Weave(Sheets[Skin], Part);

		struct FToe
		{
			double Aside, From, Long, Thick;  // of half the width, of the length, of the length, of the height
		};
		static const FToe Toes[] = {{0.68, 0.575, 0.220, 0.0080}, {0.20, 0.580, 0.205, 0.0054}, {-0.16, 0.570, 0.185, 0.0052}, {-0.50, 0.550, 0.170, 0.0050}, {-0.82, 0.520, 0.155, 0.0052}};
		for (const FToe& Toe : Toes)
		{
			constexpr int32 Steps = 11;
			Part.Rows = Steps;
			Part.Columns = 10;
			Part.Point = [&](int32 Row, int32 Column)
			{
				const double T = Row / (Steps - 1.0), Ring = Column / 10.0 * UE_DOUBLE_TWO_PI;
				const double Tip = T > 0.78 ? FMath::Sqrt(FMath::Max(1.0 - FMath::Square((T - 0.78) / 0.22), 0.0)) : 1.0;
				const double Joint = 0.10 * FMath::Exp(-FMath::Square((T - 0.50) / 0.10));
				const double Half = Toe.Thick * H * (0.86 + 0.14 * Soft(0.5, 0.8, T) + Joint) * Tip;
				// Bent over the middle joint, the tip on the ground.
				const double Height = FMath::Lerp(0.0105, 0.0035, Soft(0.35, 0.85, T)) * H + Toe.Thick * H * 0.5;
				return FVector(Ankle.X + FootLong * (Toe.From + Toe.Long * T), Ankle.Y + Inner * Wide * Toe.Aside + Half * FMath::Sin(Ring), FMath::Max(Height + Half * 0.86 * FMath::Cos(Ring), 0.05));
			};
			const auto Plain = Part.Paint;
			Part.Paint = [&](const FVector& Point, int32 Row, int32 Column)
			{
				const bool bNail = (Row == Steps - 2 || Row == Steps - 3) && (Column <= 1 || Column == 9);
				return bNail ? Mixed(Color, FLinearColor(0.72f, 0.62f, 0.52f), 0.5) : Shaded(Plain(Point, Row, Column), 0.72 + 0.28 * Soft(0.25, 0.60, Row / (Steps - 1.0)));
			};
			Weave(Sheets[Skin], Part);
			Part.Paint = Plain;
		}
	}
}

// Cuts the clothes around the body: a belted tunic to the knee, and a fur over the shoulders.
void FRadiciImmortal::Sew(FRandomStream& Random)
{
	const double H = Tall;
	const int32 Rows = Around.Num() / Turns;
	// Cloth goes straight from one high point to the next, it does not fill the hollows.
	const auto Stretch = [Rows](TArray<double>& Reach)
	{
		ParallelFor(Rows, [&Reach](int32 Row)
		{
			double Farthest[Turns];
			for (int32 Way = 0; Way < Turns; ++Way)
			{
				Farthest[Way] = 0.0;
				for (int32 Turn = 0; Turn < Turns; ++Turn)
				{
					Farthest[Way] = FMath::Max(Farthest[Way], Reach[Row * Turns + Turn] * FMath::Cos(TurnAngle(Turn - Way)));
				}
			}
			for (int32 Turn = 0; Turn < Turns; ++Turn)
			{
				double Tight = 1.0e9;
				for (int32 Way = Turn - Turns / 5; Way <= Turn + Turns / 5; ++Way)
				{
					Tight = FMath::Min(Tight, Farthest[(Way + Turns) % Turns] / FMath::Cos(TurnAngle(Way - Turn)));
				}
				Reach[Row * Turns + Turn] = Tight;
			}
		});
	};
	Stretch(Around);
	Stretch(Draped);
	for (int32 Row = Rows - 2; Row >= 0; --Row)
	{
		for (int32 Turn = 0; Turn < Turns; ++Turn)
		{
			double& Here = Draped[Row * Turns + Turn];
			Here = FMath::Max(Here, Row * RowSize < Collar ? Draped[(Row + 1) * Turns + Turn] : 0.0);
		}
	}
	const auto Look = [Rows](const TArray<double>& Reach, double Z, int32 Turn)
	{
		const double At = FMath::Clamp(Z / RowSize, 0.0, Rows - 1.001);
		const int32 Row = FMath::FloorToInt32(At);
		return FMath::Lerp(Reach[Row * Turns + Turn], Reach[(Row + 1) * Turns + Turn], At - Row);
	};
	const auto Out = [](double Reach, int32 Turn, double Z) { return FVector(Reach * FMath::Cos(TurnAngle(Turn)), Reach * FMath::Sin(TurnAngle(Turn)), Z); };

	// Once below the belt the tunic only gets wider.
	TArray<double> Widest;
	Widest.Init(0.0, Rows * Turns);
	for (int32 Row = Rows - 2; Row >= 0; --Row)
	{
		for (int32 Turn = 0; Turn < Turns; ++Turn)
		{
			Widest[Row * Turns + Turn] = Row * RowSize > Belt ? 0.0 : FMath::Max(Around[Row * Turns + Turn], Widest[(Row + 1) * Turns + Turn]);
		}
	}
	const double Hip = Puppet.RestJoint(ERadiciBone::ThighL).Z;
	double Uneven[Turns];
	for (int32 Turn = 0; Turn < Turns; ++Turn)
	{
		const FVector Edge = Out(30.0, Turn, 0.0);
		Uneven[Turn] = 5.0 * Cloudy(Edge, 17.0) + 2.6 * Cloudy(Edge, 5.0);
	}
	const auto Fold = [](double Angle) { return 0.62 * FMath::Sin(9.0 * Angle + 0.9 * FMath::Sin(2.0 * Angle + 0.6)) + 0.38 * FMath::Sin(15.0 * Angle + 1.3); };

	FWeave Tunic;
	Tunic.Rows = 58;
	Tunic.Columns = Turns;
	Tunic.bInside = true;
	Tunic.Point = [&](int32 Row, int32 Turn)
	{
		const double Top = Collar - 0.022 * H, Bottom = Hem + Uneven[Turn];
		const double Z = FMath::Lerp(Top, Bottom, Row / 57.0);
		const double Angle = TurnAngle(Turn);
		const double Body = Look(Around, Z, Turn);
		const double Crease = 0.5 * Cloudy(Out(Body, Turn, Z * 2.2), 7.0);
		if (Z > Belt)
		{
			const double Above = Z - Belt;
			return Out(Body + 1.3 + 1.7 * FMath::Exp(-FMath::Square((Above - 4.5) / 4.0)) * (1.0 + 0.35 * Fold(Angle * 1.0)) + Crease - 0.6 * FMath::Exp(-FMath::Square(Above / 1.5)), Turn, Z);
		}
		const double Under = Belt - Z;
		const double Loose = Soft(0.0, Belt - Hem, Under);
		return Out(FMath::Max(Body, Look(Widest, Z, Turn)) + 1.1 + 0.9 * Soft(0.0, 6.0, Under) + 0.13 * FMath::Max(Hip - Z, 0.0) + (0.5 + 2.1 * Loose) * Fold(Angle) * Soft(0.0, 9.0, Under) + Crease, Turn, Z);
	};
	Tunic.Paint = [&](const FVector& Point, int32 Row, int32 Turn)
	{
		FLinearColor Color = Mixed(HideColor, HidePale, 0.30 + 0.75 * Cloudy(Point, 14.0) + 0.35 * Cloudy(Point, 5.0));
		Color = Mixed(Color, HideDark, 0.70 * Soft(9.0, 0.0, Point.Z - Hem - Uneven[Turn]) * (0.75 + 0.6 * Cloudy(Point, 4.0)));
		Color = Mixed(Color, HideDark, 0.60 * FMath::Exp(-FMath::Square((Point.Z - Belt) / 3.2)));
		// A seam down each side, sewn with gut.
		const int32 FromSeam = FMath::Min(FMath::Abs(Turn - Turns / 4), FMath::Abs(Turn - 3 * Turns / 4));
		Color = FromSeam == 0 ? Mixed(Color, HideDark, Row % 2 ? 0.85 : 0.35) : FromSeam == 1 ? Shaded(Color, 1.06) : Color;
		return Shaded(Color, 1.0 + 0.22 * Cloudy(Point, 2.2));
	};
	Tunic.Hold = [this](const FVector& Point) { return TunicHold(Point); };
	Weave(Sheets[Hide], Tunic);

	// A fringe cut into the edge.
	for (int32 Strip = 0; Strip < 110; ++Strip)
	{
		const double At = (Strip + Random.FRandRange(0.1, 0.9)) / 110.0 * Turns;
		const int32 Turn = FMath::FloorToInt32(At) % Turns;
		const FVector Root = FMath::Lerp(Tunic.Point(57, Turn), Tunic.Point(57, (Turn + 1) % Turns), FMath::Frac(At)) + FVector(0.0, 0.0, 1.2);
		const FVector Away = FVector(Root.X, Root.Y, 0.0).GetSafeNormal();
		const FVector Fall = (-FVector::UpVector + Away * 0.06 + FVector::CrossProduct(Away, FVector::UpVector) * Random.FRandRange(-0.12, 0.12)).GetSafeNormal();
		Lock(Sheets[Fur], Root + Away * 0.15, Fall, Away, Random.FRandRange(3.5, 7.0), 1.15, Shaded(HideDark, 1.1), Mixed(HideColor, HideDark, 0.35), TunicHold(Root));
	}

	// The belt: a twisted thong, twice around, its ends hanging from a knot.
	for (int32 Loop = 0; Loop < 2; ++Loop)
	{
		FWeave Thong;
		Thong.Rows = 9;
		Thong.Columns = Turns;
		const double Height = Belt + (Loop ? -0.9 : 0.9);
		Thong.Point = [&, Height](int32 Row, int32 Turn)
		{
			const double Ring = -Row / 8.0 * UE_DOUBLE_TWO_PI;
			const double Middle = Look(Around, Height, Turn) + 2.0;
			const double Thick = 0.95 + 0.16 * FMath::Sin(Turn * 2.1 + Ring * 2.0 + Loop);
			return Out(Middle + Thick * FMath::Cos(Ring), Turn, Height + 0.5 * FMath::Sin(TurnAngle(Turn) * 3.0 + Loop) + Thick * FMath::Sin(Ring));
		};
		Thong.Paint = [](const FVector& Point, int32 Row, int32 Turn) { return Shaded(HideDark, 0.85 + 0.35 * FMath::Sin(Turn * 2.1 + Row * 1.57)); };
		Thong.Hold = Tunic.Hold;
		Thong.Tile = 24.0;
		Weave(Sheets[Hide], Thong);
	}
	const int32 KnotTurn = Turns - 7;
	const FVector Knot = Out(Look(Around, Belt, KnotTurn) + 3.3, KnotTurn, Belt);
	for (int32 Piece = 0; Piece < 3; ++Piece)
	{
		const FVector Away = FVector(Knot.X, Knot.Y, 0.0).GetSafeNormal(), Aside = FVector::CrossProduct(FVector::UpVector, Away);
		FWeave End;
		End.Rows = Piece ? 12 : 7;
		End.Columns = 8;
		End.Point = [=](int32 Row, int32 Column)
		{
			const double Ring = Column / 8.0 * UE_DOUBLE_TWO_PI;
			if (!Piece)
			{
				const double Up = UE_DOUBLE_PI * Row / 6.0;
				return Knot + (Away * FMath::Cos(Ring) + Aside * 1.25 * FMath::Sin(Ring)) * 1.9 * FMath::Sin(Up) + FVector(0.0, 0.0, 1.9 * FMath::Cos(Up));
			}
			const double T = Row / 11.0, Lean = Piece == 1 ? 1.0 : -0.7;
			const FVector Middle = Knot + FVector(0.0, 0.0, -1.0 - T * (Piece == 1 ? 17.0 : 13.0)) + Aside * Lean * (1.2 + 2.2 * T) + Away * (0.4 + 1.9 * T);
			const double Thick = T > 0.99 ? 0.05 : 0.62 + (T > 0.8 && T < 0.92 ? 0.5 : 0.0);
			return Middle + (Away * FMath::Cos(Ring) + Aside * FMath::Sin(Ring)) * Thick;
		};
		End.Paint = [](const FVector&, int32 Row, int32 Column) { return Shaded(HideDark, 0.9 + 0.3 * FMath::Sin(Row * 1.9 + Column * 0.8)); };
		End.Hold = [this, Knot](const FVector&) { return TunicHold(Knot); };
		End.Tile = 24.0;
		Weave(Sheets[Hide], End);
	}

	// The fur over the shoulders. It hangs straight down from the widest point above it.
	double Lower[Turns];
	for (int32 Turn = 0; Turn < Turns; ++Turn)
	{
		const double Front = FMath::Cos(TurnAngle(Turn));
		Lower[Turn] = (0.700 + 0.012 * Front - 0.020 * FMath::Square(FMath::Sin(TurnAngle(Turn)))) * H + 3.2 * Cloudy(Out(30.0, Turn, 50.0), 11.0);
	}
	// Its way down from the neck over the shoulder, measured along the cloth and not by height.
	constexpr int32 MantleRows = 26;
	TArray<FVector> Cloth;
	Cloth.SetNum(MantleRows * Turns);
	for (int32 Turn = 0; Turn < Turns; ++Turn)
	{
		TArray<FVector2D> Path;  // distance from the axis, height
		double Reach = 0.0;
		for (double Z = Collar + 0.034 * H; Z > Lower[Turn]; Z -= 0.8)
		{
			Reach = FMath::Max(Reach, Look(Draped, Z, Turn));
			Path.Add(FVector2D(Reach, Z));
		}
		for (int32 Pass = 0; Pass < 10; ++Pass)
		{
			FVector2D Before = Path[0];
			for (int32 Step = 1; Step + 1 < Path.Num(); ++Step)
			{
				const FVector2D Here = Path[Step];
				Path[Step] = (Before + Here * 2.0 + Path[Step + 1]) * 0.25;
				Before = Here;
			}
		}
		TArray<FVector2D> Lifted;
		TArray<double> Length;
		for (int32 Step = 0; Step < Path.Num(); ++Step)
		{
			const FVector2D Way = (Path[FMath::Min(Step + 1, Path.Num() - 1)] - Path[FMath::Max(Step - 1, 0)]).GetSafeNormal();
			const double Far = Length.IsEmpty() ? 0.0 : Length.Last() + FVector2D::Distance(Path[Step], Path[Step - 1]);
			Length.Add(Far);
			Lifted.Add(Path[Step] + FVector2D(-Way.Y, Way.X) * FMath::Lerp(1.0, 2.3, Soft(0.0, 5.0, Far)));
		}
		int32 Step = 0;
		for (int32 Row = 0; Row < MantleRows; ++Row)
		{
			const double Far = Length.Last() * Row / (MantleRows - 1.0);
			while (Step + 2 < Length.Num() && Length[Step + 1] < Far)
			{
				++Step;
			}
			const FVector2D Here = FMath::Lerp(Lifted[Step], Lifted[Step + 1], FMath::Clamp((Far - Length[Step]) / FMath::Max(Length[Step + 1] - Length[Step], 0.01), 0.0, 1.0));
			const double U = Row / (MantleRows - 1.0);
			Cloth[Row * Turns + Turn] = Out(Here.X + 1.0 * U * U * Fold(TurnAngle(Turn)), Turn, Here.Y);
		}
	}
	FWeave Mantle;
	Mantle.Rows = MantleRows;
	Mantle.Columns = Turns;
	Mantle.bInside = true;
	Mantle.Point = [&Cloth](int32 Row, int32 Turn) { return Cloth[Row * Turns + Turn]; };
	Mantle.Paint = [](const FVector& Point, int32 Row, int32) { return Shaded(Mixed(FurDark, HideDark, 0.4), (Row < 2 ? 0.8 : 1.0) + 0.3 * Cloudy(Point, 6.0)); };
	Mantle.Hold = [this](const FVector& Point) { return MantleHold(Point); };
	Weave(Sheets[Hide], Mantle);
	constexpr int32 Tufts = 3600;
	for (int32 Index = 0; Index < Tufts; ++Index)
	{
		// More of them along the lower edge, so it ends in hair and not in a cut.
		const double U = Index % 6 == 0 ? Random.FRandRange(0.95, 1.0) : FMath::Pow(Random.FRandRange(0.0, 1.0), 0.72);
		const double At = Random.FRandRange(0.0, static_cast<float>(Turns));
		const int32 Turn = FMath::FloorToInt32(At) % Turns, Next = (Turn + 1) % Turns;
		const int32 Row = FMath::Min(FMath::FloorToInt32(U * (MantleRows - 1.0)), MantleRows - 2);
		const double Part = U * (MantleRows - 1.0) - Row, Side = FMath::Frac(At);
		const FVector A = Mantle.Point(Row, Turn), B = Mantle.Point(Row, Next), C = Mantle.Point(Row + 1, Turn), D = Mantle.Point(Row + 1, Next);
		const FVector Root = FMath::BiLerp(A, B, C, D, Side, Part);
		const FVector Fall = (C - A).GetSafeNormal(), Across = (B - A).GetSafeNormal();
		const FVector Away = FVector::CrossProduct(Fall, Across).GetSafeNormal();
		const FVector Way = (Fall + Away * Random.FRandRange(0.25, 0.55) + Across * Random.FRandRange(-0.28, 0.28)).GetSafeNormal();
		const double Patch = 0.5 + 0.9 * Cloudy(Root, 11.0) + Random.FRandRange(-0.25, 0.25);
		const double Shade = Random.FRandRange(0.8, 1.15);
		Lock(Sheets[Fur], Root, Way, Away, Random.FRandRange(3.6, 6.4) * (U < 0.10 ? 0.75 : 1.0), Random.FRandRange(0.8, 1.35), Shaded(Mixed(FurDark, FurLight, 0.25 * Patch), 0.75 * Shade), Shaded(Mixed(FurDark, FurLight, Patch), Shade), MantleHold(Root));
	}
}

// Locks laid on the hair the character core gives: from the crown down, never over the eyes or the lips.
void FRadiciImmortal::Comb(const TArray<FVector>& Scalp, const TArray<FVector>& Outwards, const FLinearColor& Color, const FVector& Eye, const FBox& Mouth, FRandomStream& Random)
{
	if (Scalp.IsEmpty())
	{
		return;
	}
	const FVector Head = Puppet.RestJoint(ERadiciBone::Head);
	double Top = Head.Z;
	for (const FVector& Point : Scalp)
	{
		Top = FMath::Max(Top, Point.Z);
	}
	const FVector Crown(Head.X - 0.012 * Tall, 0.0, Top);
	const FVector Lips = Mouth.IsValid ? Mouth.GetCenter() : Eye - FVector(0.0, Eye.Y, 0.04 * Tall);
	constexpr int32 Steps = 5;
	struct FPath
	{
		FVector Points[Steps + 1], Out[Steps + 1];
		bool bGood = false, bBeard = false;
	};
	TArray<int32> Roots;
	for (int32 Index = 0; Index < 1500; ++Index)
	{
		Roots.Add(Random.RandHelper(Scalp.Num()));
	}
	TArray<FPath> Paths;
	Paths.SetNum(Roots.Num());
	ParallelFor(Roots.Num(), [&](int32 Index)
	{
		FPath& Path = Paths[Index];
		FVector Point = Scalp[Roots[Index]], Out = Outwards[Roots[Index]];
		const bool bFace = Point.X > Head.X + 0.030 * Tall;
		const bool bBeard = bFace && Point.Z < Eye.Z - 0.012 * Tall;
		const bool bAbove = bBeard && Point.Z > Lips.Z;  // a moustache
		if ((bFace && !bBeard && Point.Z < Eye.Z + 0.035 * Tall) || (bBeard && FMath::Abs(Point.Z - Lips.Z) < 0.0065 * Tall && FMath::Abs(Point.Y) < 0.021 * Tall))
		{
			return;  // eyebrows stay as they are, and the lips free
		}
		const double Step = (bBeard ? bAbove ? 0.30 : 0.46 : 1.55) * (0.75 + 0.5 * FMath::Frac(Index * 0.618));
		Path.bBeard = bBeard;
		for (int32 At = 0; At <= Steps; ++At)
		{
			const double Lift = bBeard ? 0.10 + 0.07 * At : 0.10 + 0.34 * FMath::Sin(UE_DOUBLE_PI * (At + 0.6) / (Steps + 1.5));
			Path.Points[At] = Point + Out * (Lift + 0.10 * FMath::Frac(Index * 0.37));
			Path.Out[At] = Out;
			if (!bBeard && At > 1 && Point.X > Head.X + 0.022 * Tall && Point.Z < Eye.Z + 0.026 * Tall && FMath::Abs(Point.Y) < 0.046 * Tall)
			{
				// It would fall over the face: it ends here.
				for (int32 Rest = At; Rest <= Steps; ++Rest)
				{
					Path.Points[Rest] = Path.Points[At];
					Path.Out[Rest] = Out;
				}
				break;
			}
			const double Down = bBeard ? 1.0 : Soft(Top, Head.Z + 0.03 * Tall, Point.Z);
			FVector Way = FMath::Lerp((Point - Crown).GetSafeNormal(1e-4, -FVector::XAxisVector), -FVector::UpVector + FVector(-0.25, 0.0, 0.0), 0.25 + 0.75 * Down);
			Way += FVector(0.35 * FMath::Sin(Index * 1.7), 0.35 * FMath::Sin(Index * 2.9 + At), 0.0) * 0.35;
			if (bAbove)
			{
				Way = FVector(-0.2, Point.Y < 0.0 ? -1.0 : 1.0, -0.45);
			}
			Way = (Way - Out * FVector::DotProduct(Way, Out)).GetSafeNormal(1e-4, -FVector::UpVector);
			const FVector Ahead = Point + Way * Step;
			double Best = 1.0e9;
			int32 Nearest = 0;
			for (int32 Other = 0; Other < Scalp.Num(); ++Other)
			{
				const double Distance = FVector::DistSquared(Scalp[Other], Ahead);
				if (Distance < Best)
				{
					Best = Distance;
					Nearest = Other;
				}
			}
			// Where the hair ends the lock hangs free.
			Point = Best < 2.2 ? Ahead - Outwards[Nearest] * FVector::DotProduct(Ahead - Scalp[Nearest], Outwards[Nearest]) : Ahead;
			Out = Best < 2.2 ? Outwards[Nearest] : (Out + FVector(0.0, 0.0, 0.1)).GetSafeNormal();
		}
		Path.bGood = true;
	});
	FSheet& Sheet = Sheets[Hair];
	for (const FPath& Path : Paths)
	{
		if (!Path.bGood)
		{
			continue;
		}
		const double Shade = Random.FRandRange(0.75, 1.35), Wide = Random.FRandRange(0.55, 1.05) * (Path.bBeard ? 0.42 : 1.0);
		const FHold Hold = HoldOf(Path.Points[0]);
		const int32 First = Sheet.Points.Num();
		for (int32 At = 0; At <= Steps; ++At)
		{
			const FVector Way = (Path.Points[FMath::Min(At + 1, Steps)] - Path.Points[FMath::Max(At - 1, 0)]).GetSafeNormal(1e-4, -FVector::UpVector);
			const FVector Side = FVector::CrossProduct(Path.Out[At], Way).GetSafeNormal(1e-4, FVector::YAxisVector);
			const double T = At / static_cast<double>(Steps);
			const double Half = Wide * 0.5 * (1.0 - 0.9 * T * T);
			const FLinearColor Here = Shaded(Mixed(Color, FLinearColor(0.46f, 0.36f, 0.27f), 0.22), Shade * FMath::Lerp(0.82, 1.2, T));
			Sheet.Add(Path.Points[At] - Side * Half, (Path.Out[At] - Side * 0.45).GetSafeNormal(), Way, FVector2D(0.0, T), Here, Hold);
			Sheet.Add(Path.Points[At] + Side * Half, (Path.Out[At] + Side * 0.45).GetSafeNormal(), Way, FVector2D(1.0, T), Here, Hold);
			if (At < Steps)
			{
				const int32 A = First + At * 2;
				Sheet.Triangles.Append({A, A + 1, A + 2, A + 1, A + 3, A + 2});
			}
		}
	}
}

void FRadiciImmortal::Show(UProceduralMeshComponent& Target)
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
	const TArray<FVector2D> SameUVs;
	const TArray<FLinearColor> SamePaint;
	for (int32 Index = 0; Index < Sheets.Num(); ++Index)
	{
		FSheet& Sheet = Sheets[Index];
		constexpr int32 Batch = 1024;
		ParallelFor(FMath::DivideAndRoundUp(Sheet.Points.Num(), Batch), [&](int32 Part)
		{
			const int32 End = FMath::Min((Part + 1) * Batch, Sheet.Points.Num());
			for (int32 Point = Part * Batch; Point < End; ++Point)
			{
				const FHold& Hold = Sheet.Holds[Point];
				FTurn Here = {FVector3f::ZeroVector, FVector3f::ZeroVector, FVector3f::ZeroVector, FVector3f::ZeroVector};
				for (int32 Carrier = 0; Carrier < 4; ++Carrier)
				{
					if (Hold.Share[Carrier] > 0.0f)
					{
						const FTurn& Bone = Bones[Hold.Bone[Carrier]];
						Here.X += Bone.X * Hold.Share[Carrier];
						Here.Y += Bone.Y * Hold.Share[Carrier];
						Here.Z += Bone.Z * Hold.Share[Carrier];
						Here.Place += Bone.Place * Hold.Share[Carrier];
					}
				}
				const auto Turned = [&Here](const FVector3f& Way) { return Here.X * Way.X + Here.Y * Way.Y + Here.Z * Way.Z; };
				Sheet.ShownPoints[Point] = FVector(Turned(Sheet.Points[Point]) + Here.Place);
				Sheet.ShownNormals[Point] = FVector(Turned(Sheet.Normals[Point]).GetSafeNormal());
				Sheet.ShownAlong[Point].TangentX = FVector(Turned(Sheet.Along[Point]).GetSafeNormal());
			}
		});
		Target.UpdateMeshSection_LinearColor(Index, Sheet.ShownPoints, Sheet.ShownNormals, SameUVs, SamePaint, Sheet.ShownAlong, false);
	}
}

FVector FRadiciImmortal::Palm(int32 Side) const
{
	const ERadiciBone Hand = Side ? ERadiciBone::HandR : ERadiciBone::HandL, Fore = Side ? ERadiciBone::ForearmR : ERadiciBone::ForearmL;
	const FVector Wrist = Puppet.RestJoint(Hand);
	return Puppet.Move(Hand).TransformPosition(Wrist + (Wrist - Puppet.RestJoint(Fore)).GetSafeNormal() * Tall * 0.045);
}
