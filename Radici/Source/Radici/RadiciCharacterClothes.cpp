#include "RadiciCharacter.h"

#include "RadiciPaint.h"

#include "Async/ParallelFor.h"

using namespace RadiciPaint;

namespace
{
	// The same colors as the people of the band.
	const FLinearColor HideColor(0.49f, 0.345f, 0.23f), HidePale(0.63f, 0.49f, 0.35f), HideDark(0.27f, 0.185f, 0.125f);
	const FLinearColor FurDark(0.33f, 0.25f, 0.18f), FurLight(0.68f, 0.56f, 0.42f);
	// Saelith's: deer, scraped thin and bleached for the dress, with its spots for the cape.
	const FLinearColor DressColor(0.66f, 0.55f, 0.42f), DressPale(0.79f, 0.70f, 0.57f), DressDark(0.43f, 0.32f, 0.22f);
	const FLinearColor DeerColor(0.50f, 0.335f, 0.215f), DeerDark(0.33f, 0.215f, 0.14f), DeerSpot(0.83f, 0.74f, 0.61f);
	const FLinearColor DownDark(0.66f, 0.59f, 0.50f), DownLight(0.90f, 0.86f, 0.79f);
	const FLinearColor ThongPale(0.57f, 0.43f, 0.30f), ThongDark(0.30f, 0.20f, 0.135f);
	const FLinearColor ShoeColor(0.43f, 0.305f, 0.205f), WrapColor(0.58f, 0.46f, 0.335f);
	const FLinearColor BoneColor(0.84f, 0.78f, 0.67f);

	// The folds of something that hangs, by angle.
	double Fold(double Angle)
	{
		return 0.62 * FMath::Sin(9.0 * Angle + 0.9 * FMath::Sin(2.0 * Angle + 0.6)) + 0.38 * FMath::Sin(15.0 * Angle + 1.3);
	}

	// Always the same number between 0 and 1 for the same two.
	double Chance(int32 A, int32 B, double Seed)
	{
		return FMath::Frac(FMath::Abs(FMath::Sin(A * 127.1 + B * 311.7 + Seed * 74.7)) * 43758.5453);
	}

	FLinearColor ShoePaint(const FVector& Point)
	{
		return Shaded(Mixed(ShoeColor, HideDark, 0.35 + 0.9 * Cloudy(Point, 5.0) + 0.5 * FMath::Max(1.0 - Point.Z / 3.0, 0.0)), 1.0 + 0.25 * Cloudy(Point, 1.8));
	}
}

// ---------------------------------------------------------------------------
// What carries the clothes
// ---------------------------------------------------------------------------
// The tunic hangs from the chest; below the belt the legs push it forward and back.
FRadiciCharacter::FHold FRadiciCharacter::TunicHold(const FVector& Point) const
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
FRadiciCharacter::FHold FRadiciCharacter::MantleHold(const FVector& Point) const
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

FVector FRadiciCharacter::ShinAt(int32 Side, double Z) const
{
	const FVector Ankle = Puppet.RestJoint(Side ? ERadiciBone::FootR : ERadiciBone::FootL), Knee = Puppet.RestJoint(Side ? ERadiciBone::ShinR : ERadiciBone::ShinL);
	const FVector Here = FMath::Lerp(Ankle, Knee, FMath::Clamp((Z - Ankle.Z) / (Knee.Z - Ankle.Z), 0.0, 1.0));
	return FVector(Here.X, Here.Y, Z);
}

// Shoes up to the ankle, then strips wound around the shin, each over the edge of the one below.
bool FRadiciCharacter::Wrapped(const FVector& Point, double& Thick, double& Slope, FLinearColor& Color) const
{
	if (Point.Z > WrapTop)
	{
		return false;
	}
	const double ShoeTop = 0.064 * Tall;
	if (Point.Z < ShoeTop)
	{
		Thick = 0.55 + 0.45 * Soft(ShoeTop - 2.2, ShoeTop - 0.6, Point.Z);
		Slope = 0.0;
		Color = Shaded(ShoePaint(Point), 1.0 + 0.22 * Soft(ShoeTop - 2.0, ShoeTop - 0.8, Point.Z));
		return true;
	}
	const int32 Side = Point.Y > 0.0 ? 1 : 0;
	const FVector Off = Point - ShinAt(Side, Point.Z);
	const double Turn = FMath::Atan2(Side ? Off.Y : -Off.Y, Off.X) / UE_DOUBLE_TWO_PI;
	// 0 at the lower edge of a strip, 1 where the next one covers it.
	const double Strip = (Point.Z - ShoeTop) / 4.4 + 0.10 * Cloudy(Point, 6.0) + Turn;
	const double Up = FMath::Frac(Strip + 100.0);
	Thick = 0.85 - 0.50 * Up;
	Slope = 0.22 * (1.0 - 2.0 * Up);
	Color = Mixed(WrapColor, DressPale, 0.35 + 0.8 * Cloudy(Point, 7.0) + 0.16 * FMath::Sin(FMath::FloorToDouble(Strip) * 2.4));
	Color = Shaded(Mixed(Color, DressDark, 0.75 * Soft(0.74, 1.0, Up)), 1.0 + 0.10 * Soft(0.30, 0.0, Up) + 0.18 * Cloudy(Point, 1.9));
	return true;
}

// ---------------------------------------------------------------------------
// The tailor's measures
// ---------------------------------------------------------------------------
// Cloth goes straight from one high point of the body to the next, it does not fill the hollows.
void FRadiciCharacter::Measure()
{
	const int32 Rows = Reaches.Num() / Turns;
	double Cosine[Turns];
	for (int32 Turn = 0; Turn < Turns; ++Turn)
	{
		Cosine[Turn] = FMath::Cos(Turn * UE_DOUBLE_TWO_PI / Turns);
	}
	ParallelFor(Rows * 2, [this, Rows, &Cosine](int32 Index)
	{
		double* Reach = &(Index < Rows ? Reaches : Draped)[Index % Rows * Turns];
		double Farthest[Turns];
		for (int32 Way = 0; Way < Turns; ++Way)
		{
			Farthest[Way] = 0.0;
			for (int32 Turn = 0; Turn < Turns; ++Turn)
			{
				Farthest[Way] = FMath::Max(Farthest[Way], Reach[Turn] * Cosine[(Turn - Way + Turns) % Turns]);
			}
		}
		for (int32 Turn = 0; Turn < Turns; ++Turn)
		{
			double Tight = 1.0e9;
			for (int32 Off = -Turns / 5; Off <= Turns / 5; ++Off)
			{
				Tight = FMath::Min(Tight, Farthest[(Turn + Off + Turns) % Turns] / Cosine[(Off + Turns) % Turns]);
			}
			Reach[Turn] = Tight;
		}
	});
	for (int32 Row = Rows - 2; Row >= 0; --Row)
	{
		for (int32 Turn = 0; Turn < Turns; ++Turn)
		{
			double& Here = Draped[Row * Turns + Turn];
			Here = FMath::Max(Here, Row * RowSize < Collar ? Draped[(Row + 1) * Turns + Turn] : 0.0);
		}
	}
}

double FRadiciCharacter::Look(const TArray<double>& Reach, double Z, int32 Turn) const
{
	const int32 Rows = Reach.Num() / Turns;
	const double At = FMath::Clamp(Z / RowSize, 0.0, Rows - 1.001);
	const int32 Row = FMath::FloorToInt32(At);
	return FMath::Lerp(Reach[Row * Turns + Turn], Reach[(Row + 1) * Turns + Turn], At - Row);
}

FVector FRadiciCharacter::Around(double Reach, double Turn, double Z) const
{
	const double Angle = Turn * UE_DOUBLE_TWO_PI / Turns;
	return FVector(Reach * FMath::Cos(Angle), Reach * FMath::Sin(Angle), Z);
}

// ---------------------------------------------------------------------------
// A garment with a belt
// ---------------------------------------------------------------------------
TArray<FVector> FRadiciCharacter::CutTunic(const FCut& Cut)
{
	const double H = Tall;
	// Once below the belt it only gets wider.
	TArray<double> Widest;
	Widest.Init(0.0, Reaches.Num());
	for (int32 Row = Reaches.Num() / Turns - 2; Row >= 0; --Row)
	{
		for (int32 Turn = 0; Turn < Turns; ++Turn)
		{
			Widest[Row * Turns + Turn] = Row * RowSize > Belt ? 0.0 : FMath::Max(Reaches[Row * Turns + Turn], Widest[(Row + 1) * Turns + Turn]);
		}
	}
	const double Hip = Puppet.RestJoint(ERadiciBone::ThighL).Z;
	double Uneven[Turns];
	for (int32 Turn = 0; Turn < Turns; ++Turn)
	{
		const FVector Edge = Around(30.0, Turn, 0.0);
		Uneven[Turn] = Cut.Ragged * (5.0 * Cloudy(Edge, 17.0) + 2.6 * Cloudy(Edge, 5.0));
	}

	FWeave Tunic;
	Tunic.Rows = Cut.Rows;
	Tunic.Columns = Turns;
	Tunic.bInside = true;
	Tunic.Point = [&](int32 Row, int32 Turn)
	{
		const double Top = Collar - 0.022 * H, Bottom = Hem + Uneven[Turn];
		const double Z = FMath::Lerp(Top, Bottom, Row / (Cut.Rows - 1.0));
		const double Angle = Turn * UE_DOUBLE_TWO_PI / Turns;
		const double Body = Look(Reaches, Z, Turn);
		const double Crease = 0.5 * Cloudy(Around(Body, Turn, Z * 2.2), 7.0);
		if (Z > Belt)
		{
			const double Above = Z - Belt;
			return Around(Body + 1.3 + Cut.Blouse * FMath::Exp(-FMath::Square((Above - 4.5) / 4.0)) * (1.0 + 0.35 * Fold(Angle)) + Crease - 0.6 * FMath::Exp(-FMath::Square(Above / 1.5)), Turn, Z);
		}
		const double Under = Belt - Z;
		const double Loose = Soft(0.0, Belt - Hem, Under);
		return Around(FMath::Max(Body, Look(Widest, Z, Turn)) + 1.1 + 0.9 * Soft(0.0, 6.0, Under) + Cut.Flare * FMath::Max(Hip - Z, 0.0) + Cut.Folds * (0.5 + 2.1 * Loose) * Fold(Angle) * Soft(0.0, 9.0, Under) + Crease, Turn, Z);
	};
	Tunic.Paint = [&](const FVector& Point, int32 Row, int32 Turn)
	{
		FLinearColor Color = Mixed(Cut.Color, Cut.Pale, 0.30 + 0.75 * Cloudy(Point, 14.0) + 0.35 * Cloudy(Point, 5.0));
		Color = Mixed(Color, Cut.Dark, Cut.Worn * Soft(9.0, 0.0, Point.Z - Hem - Uneven[Turn]) * (0.75 + 0.6 * Cloudy(Point, 4.0)));
		Color = Mixed(Color, Cut.Dark, 0.86 * Cut.Worn * FMath::Exp(-FMath::Square((Point.Z - Belt) / 3.2)));
		// A seam down each side, sewn with gut.
		const int32 FromSeam = FMath::Min(FMath::Abs(Turn - Turns / 4), FMath::Abs(Turn - 3 * Turns / 4));
		Color = FromSeam == 0 ? Mixed(Color, Cut.Dark, Row % 2 ? 0.85 : 0.35) : FromSeam == 1 ? Shaded(Color, 1.06) : Color;
		return Shaded(Color, 1.0 + 0.22 * Cloudy(Point, 2.2));
	};
	Tunic.Hold = [this](const FVector& Point) { return TunicHold(Point); };
	Weave(Sheets[Hide], Tunic);

	ClearArms([&](const FVector& Point)
	{
		const double Top = Collar - 0.022 * H;
		const int32 Turn = (FMath::RoundToInt32(FMath::Atan2(Point.Y, Point.X) / UE_DOUBLE_TWO_PI * Turns) + Turns) % Turns;
		const int32 Row = FMath::RoundToInt32((Top - Point.Z) / (Top - Hem - Uneven[Turn]) * (Cut.Rows - 1.0));
		return Row < Cut.Rows ? FVector2D(Tunic.Point(FMath::Max(Row, 0), Turn)).Size() : 0.0;
	});

	TArray<FVector> Edge;
	for (int32 Turn = 0; Turn < Turns; ++Turn)
	{
		Edge.Add(Tunic.Point(Cut.Rows - 1, Turn));
	}
	return Edge;
}

// The wider the clothes, the farther out: from the elbow to the fingertips nothing of an arm is in them.
void FRadiciCharacter::ClearArms(TFunctionRef<double(const FVector& Point)> Reach)
{
	constexpr double Least = 9.0, Most = 34.0;
	const double Wrist = FMath::Max(Wrists[1], 0.012 * Tall);
	Puppet.ArmsOut = Least;
	for (int32 Part = 0; Part <= 17; ++Part)
	{
		while (Puppet.ArmsOut < Most)
		{
			FVector Elbow, Hand;
			Puppet.Hang(1, FVector(4.0, Puppet.ArmsOut, 15.0), Elbow, Hand);
			// 0 to 1 along the forearm, then on to the fingertips.
			const double T = Part / 10.0;
			const FVector Point = Puppet.RestJoint(ERadiciBone::UpperArmR) + Elbow + (Hand - Elbow) * T;
			if (FVector2D(Point).Size() - Wrist * FMath::Lerp(1.7, 1.0, FMath::Min(T, 1.0)) - 1.0 > Reach(Point))
			{
				break;
			}
			Puppet.ArmsOut += 0.5;
		}
	}
}

// Strips cut into an edge.
void FRadiciCharacter::Fringe(const TArray<FVector>& Edge, int32 Strips, double Short, double Long, double Wide, const FLinearColor& Dark, const FLinearColor& Light, bool bOnCover)
{
	FRandomStream Random(11);
	const int32 Count = Edge.Num(), First = Sheets[Fur].GrowLocks(Strips);
	for (int32 Strip = 0; Strip < Strips; ++Strip)
	{
		const double At = (Strip + Random.FRandRange(0.1, 0.9)) / Strips * Count;
		const int32 Turn = FMath::FloorToInt32(At) % Count;
		const FVector Root = FMath::Lerp(Edge[Turn], Edge[(Turn + 1) % Count], FMath::Frac(At)) + FVector(0.0, 0.0, FMath::Min(1.2, 0.3 * Short));
		const FVector Away = FVector(Root.X, Root.Y, 0.0).GetSafeNormal();
		const FVector Fall = (-FVector::UpVector + Away * 0.06 + FVector::CrossProduct(Away, FVector::UpVector) * Random.FRandRange(-0.12, 0.12)).GetSafeNormal();
		Lock(Sheets[Fur], First + Strip * LockPoints, Root + Away * 0.15, Fall, Away, Random.FRandRange(Short, Long), Wide, Dark, Light, bOnCover ? MantleHold(Root) : TunicHold(Root));
	}
}

// ---------------------------------------------------------------------------
// A hide over the shoulders
// ---------------------------------------------------------------------------
// It hangs straight down from the widest point above it. Its rows are measured along the hide, not by height.
void FRadiciCharacter::Drape(const double (&Lower)[Turns], double AtNeck, double AtEdge, double Folds)
{
	Cover.SetNum(CoverRows * Turns);
	ParallelFor(Turns, [&](int32 Turn)
	{
		TArray<FVector2D> Path;  // distance from the axis, height
		double Reach = 0.0;
		for (double Z = Collar + 0.034 * Tall; Z > Lower[Turn]; Z -= 0.8)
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
			Lifted.Add(Path[Step] + FVector2D(-Way.Y, Way.X) * FMath::Lerp(AtNeck, AtEdge, Soft(0.0, 5.0, Far)));
		}
		int32 Step = 0;
		for (int32 Row = 0; Row < CoverRows; ++Row)
		{
			const double Far = Length.Last() * Row / (CoverRows - 1.0);
			while (Step + 2 < Length.Num() && Length[Step + 1] < Far)
			{
				++Step;
			}
			const FVector2D Here = FMath::Lerp(Lifted[Step], Lifted[Step + 1], FMath::Clamp((Far - Length[Step]) / FMath::Max(Length[Step + 1] - Length[Step], 0.01), 0.0, 1.0));
			const double U = Row / (CoverRows - 1.0);
			Cover[Row * Turns + Turn] = Around(Here.X + Folds * U * U * Fold(Turn * UE_DOUBLE_TWO_PI / Turns), Turn, Here.Y);
		}
	});
}

// A point of the cover between its own, on a smooth curve.
FVector FRadiciCharacter::CoverAt(double Row, double Turn) const
{
	const int32 R = FMath::Clamp(FMath::FloorToInt32(Row), 0, CoverRows - 2), T = FMath::FloorToInt32(Turn);
	const auto Smooth = [](const FVector& A, const FVector& B, const FVector& C, const FVector& D, double X)
	{
		return B + 0.5 * X * (C - A + X * (2.0 * A - 5.0 * B + 4.0 * C - D + X * (3.0 * (B - C) + D - A)));
	};
	FVector Rows[4];
	for (int32 Index = 0; Index < 4; ++Index)
	{
		const FVector* Line = &Cover[FMath::Clamp(R + Index - 1, 0, CoverRows - 1) * Turns];
		Rows[Index] = Smooth(Line[(T - 1 + 2 * Turns) % Turns], Line[(T + 2 * Turns) % Turns], Line[(T + 1 + 2 * Turns) % Turns], Line[(T + 2 + 2 * Turns) % Turns], Turn - T);
	}
	return Smooth(Rows[0], Rows[1], Rows[2], Rows[3], Row - R);
}

void FRadiciCharacter::Tuft(int32 Count, double From, double To, double Short, double Long, const FLinearColor& Dark, const FLinearColor& Light)
{
	// What is left to chance comes first, in order, so that no tuft changes its place.
	struct FChance
	{
		double Pick, Along, At, Lift, Lean, Tone, Shade, Reach, Half;
	};
	FRandomStream Random(31);
	TArray<FChance> Chances;
	Chances.Reserve(Count);
	for (int32 Index = 0; Index < Count; ++Index)
	{
		FChance& Of = Chances.AddDefaulted_GetRef();
		Of.Pick = Random.FRand();
		Of.Along = Random.FRand();
		Of.At = Random.FRandRange(0.0, static_cast<float>(Turns));
		Of.Lift = Random.FRandRange(0.25, 0.55);
		Of.Lean = Random.FRandRange(-0.28, 0.28);
		Of.Tone = Random.FRandRange(-0.25, 0.25);
		Of.Shade = Random.FRandRange(0.8, 1.15);
		Of.Reach = Random.FRandRange(Short, Long);
		Of.Half = Random.FRandRange(0.57, 0.95);
	}
	const int32 OneIn = FMath::Max(Detail.Fur, 1), Tufts = FMath::DivideAndRoundUp(Count, OneIn);
	const double Wide = FMath::Sqrt(static_cast<double>(OneIn));
	FSheet& Sheet = Sheets[Fur];
	const int32 First = Sheet.GrowLocks(Tufts);
	ParallelFor(TEXT("Radici.Tuft"), Tufts, 128, [&](int32 Index)
	{
		const auto& [Pick, Along, At, Lift, Lean, Tone, Shade, Reach, Half] = Chances[Index * OneIn];
		// More of them along both edges: below it ends in hair and not in a cut, and around the neck they stand up.
		const bool bEdge = Pick < 0.17, bUp = Pick > 0.93 && From == 0.0;
		const double U = bUp ? 0.030 * Along : FMath::Lerp(From, To, bEdge ? 0.95 + 0.05 * Along : FMath::Pow(Along, 0.72));
		const int32 Turn = FMath::FloorToInt32(At) % Turns, Next = (Turn + 1) % Turns;
		const int32 Row = FMath::Min(FMath::FloorToInt32(U * (CoverRows - 1.0)), CoverRows - 2);
		const FVector &A = Cover[Row * Turns + Turn], &B = Cover[Row * Turns + Next], &C = Cover[(Row + 1) * Turns + Turn], &D = Cover[(Row + 1) * Turns + Next];
		const FVector Root = FMath::BiLerp(A, B, C, D, FMath::Frac(At), U * (CoverRows - 1.0) - Row);
		const FVector Fall = (C - A).GetSafeNormal(), Across = (B - A).GetSafeNormal();
		const FVector Away = FVector::CrossProduct(Fall, Across).GetSafeNormal();
		const double Patch = 0.5 + 0.9 * Cloudy(Root, 11.0) + Tone;
		const FVector Way = bUp ? Away * (0.6 + Lift) - Fall + Across * Lean : Fall + Away * Lift + Across * Lean;
		Lock(Sheet, First + Index * LockPoints, Root, Way.GetSafeNormal(), Away, Reach * (bUp ? 0.5 : U < 0.10 ? 0.75 : 1.0), Half * Wide, Shaded(Mixed(Dark, Light, 0.25 * Patch), 0.75 * Shade), Shaded(Mixed(Dark, Light, Patch), Shade), MantleHold(Root));
	});
}

FVector FRadiciCharacter::OverClothes(const FVector& Point) const
{
	const FVector2D Flat(Point);
	const double Reach = Flat.Size();
	if (Cover.IsEmpty() || Point.Z > Collar + 0.055 * Tall || Reach < 1.0)
	{
		return Point;
	}
	const double At = FMath::Fmod(FMath::Atan2(Flat.Y, Flat.X) / UE_DOUBLE_TWO_PI * Turns + Turns, static_cast<double>(Turns));
	const int32 Turn = FMath::FloorToInt32(At) % Turns, Next = (Turn + 1) % Turns;
	const double Side = FMath::Frac(At);
	const FVector2D Here(Reach, Point.Z);
	double Best = 1.0e9, Away = 0.0;
	FVector2D Out = FVector2D::ZeroVector;
	const auto Meet = [&](const FVector2D& A, const FVector2D& B, double Thick)
	{
		const FVector2D Way = B - A;
		const double Length = FMath::Max(Way.Size(), 0.01);
		const FVector2D Off = Here - A - Way * FMath::Clamp(FVector2D::DotProduct(Here - A, Way) / (Length * Length), 0.0, 1.0);
		if (Off.Size() < Best)
		{
			Best = Off.Size();
			Out = FVector2D(-Way.Y, Way.X) / Length;
			Away = Thick - (FVector2D::DotProduct(Off, Out) < 0.0 ? -Best : Best);
		}
	};
	const auto Edge = [&](int32 Row)
	{
		const FVector &A = Cover[Row * Turns + Turn], &B = Cover[Row * Turns + Next];
		return FVector2D(FMath::Lerp(FVector2D(A).Size(), FVector2D(B).Size(), Side), FMath::Lerp(A.Z, B.Z, Side));
	};
	FVector2D Last = Edge(0);
	for (int32 Row = 1; Row < CoverRows; ++Row)
	{
		const FVector2D Now = Edge(Row);
		Meet(Last, Now, CoverThick[Row]);
		Last = Now;
	}
	// Below the edge of the hide it falls on what is under it.
	const double Thick = CoverThick[CoverRows - 1];
	for (int32 Step = 1; Step <= 6 && Point.Z < Last.Y + 12.0; ++Step)
	{
		const double Z = Last.Y - 12.0;
		const FVector2D Now(FMath::Max(Last.X - 3.5, FMath::Lerp(Look(Reaches, Z, Turn), Look(Reaches, Z, Next), Side) + 2.6), Z);
		Meet(Last, Now, Thick);
		Last = Now;
	}
	if (Away <= 0.0)
	{
		return Point;
	}
	const FVector2D Moved = Here + Out * Away;
	return FVector(Flat * (Moved.X / Reach), Moved.Y);
}

// ---------------------------------------------------------------------------
// The Immortal: a belted tunic to the knee, and a fur
// ---------------------------------------------------------------------------
void FRadiciCharacter::SewHides()
{
	const double H = Tall;
	FCut Cut;
	Cut.Color = HideColor;
	Cut.Pale = HidePale;
	Cut.Dark = HideDark;
	Fringe(CutTunic(Cut), 110, 3.5, 7.0, 1.15, Shaded(HideDark, 1.1), Mixed(HideColor, HideDark, 0.35), false);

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
			const double Middle = Look(Reaches, Height, Turn) + 2.0;
			const double Thick = 0.95 + 0.16 * FMath::Sin(Turn * 2.1 + Ring * 2.0 + Loop);
			return Around(Middle + Thick * FMath::Cos(Ring), Turn, Height + 0.5 * FMath::Sin(Turn * UE_DOUBLE_TWO_PI / Turns * 3.0 + Loop) + Thick * FMath::Sin(Ring));
		};
		Thong.Paint = [](const FVector&, int32 Row, int32 Turn) { return Shaded(HideDark, 0.85 + 0.35 * FMath::Sin(Turn * 2.1 + Row * 1.57)); };
		Thong.Hold = [this](const FVector& Point) { return TunicHold(Point); };
		Thong.Tile = 24.0;
		Weave(Sheets[Hide], Thong);
	}
	const int32 KnotTurn = Turns - 7;
	const FVector Knot = Around(Look(Reaches, Belt, KnotTurn) + 3.3, KnotTurn, Belt);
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

	double Lower[Turns];
	for (int32 Turn = 0; Turn < Turns; ++Turn)
	{
		const FVector Way = Around(1.0, Turn, 0.0);
		Lower[Turn] = (0.700 + 0.012 * Way.X - 0.020 * Way.Y * Way.Y) * H + 3.2 * Cloudy(Around(30.0, Turn, 50.0), 11.0);
	}
	Drape(Lower, 1.0, 2.3, 1.0);
	FWeave Mantle;
	Mantle.Rows = CoverRows;
	Mantle.Columns = Turns;
	Mantle.bInside = true;
	Mantle.Point = [this](int32 Row, int32 Turn) { return Cover[Row * Turns + Turn]; };
	// Between the tufts one sees the wool under them, not the hide.
	Mantle.Paint = [](const FVector& Point, int32 Row, int32) { return Shaded(Mixed(FurDark, FurLight, 0.20 + 0.5 * Cloudy(Point, 11.0)), (Row < 2 ? 0.75 : 0.95) + 0.3 * Cloudy(Point, 3.0)); };
	Mantle.Hold = [this](const FVector& Point) { return MantleHold(Point); };
	Weave(Sheets[Hide], Mantle);
	Tuft(8200, 0.0, 1.0, 3.6, 6.4, FurDark, FurLight);
	for (double& Thick : CoverThick)
	{
		Thick = 2.4;
	}
}

// ---------------------------------------------------------------------------
// Saelith: a pale dress below the knee, a cape with the spots of a deer, strips around the shins
// ---------------------------------------------------------------------------
void FRadiciCharacter::SewDress()
{
	const double H = Tall;
	FCut Cut;
	Cut.Rows = 66;
	Cut.Ragged = 0.30;
	Cut.Flare = 0.10;
	Cut.Folds = 0.85;
	Cut.Blouse = 1.0;
	Cut.Worn = 0.38;
	Cut.Color = DressColor;
	Cut.Pale = DressPale;
	Cut.Dark = DressDark;
	Fringe(CutTunic(Cut), 170, 3.6, 5.2, 0.80, Mixed(DressColor, DressDark, 0.65), Mixed(DressColor, DressPale, 0.3), false);

	const auto OnDress = [this](const FVector& Point) { return TunicHold(Point); };
	const auto OnCape = [this](const FVector& Point) { return MantleHold(Point); };

	// A belt braided from three thongs; the ends hang at her side with a bone on each.
	constexpr int32 Crossings = 15, Steps = Crossings * 10;
	for (int32 Strand = 0; Strand < 3; ++Strand)
	{
		TArray<FVector> Line;
		for (int32 Step = 0; Step < Steps; ++Step)
		{
			const double Turn = Step * static_cast<double>(Turns) / Steps, Swing = UE_DOUBLE_TWO_PI * (Step * static_cast<double>(Crossings) / Steps + Strand / 3.0);
			const int32 Here = FMath::FloorToInt32(Turn) % Turns;
			const double Waist = FMath::Lerp(Look(Reaches, Belt, Here), Look(Reaches, Belt, (Here + 1) % Turns), FMath::Frac(Turn));
			Line.Add(Around(Waist + 2.0 + 0.45 * FMath::Sin(2.0 * Swing), Turn, Belt + 1.15 * FMath::Sin(Swing)));
		}
		const FLinearColor Color = Strand == 1 ? Mixed(ThongPale, ThongDark, 0.6) : Shaded(ThongPale, Strand ? 0.92 : 1.06);
		Cord(Sheets[Hide], Line, 1.15, true, [&Color](int32 Step) { return Shaded(Color, 0.94 + 0.10 * FMath::Sin(Step * 1.9)); }, OnDress);
	}
	const int32 KnotTurn = 7;
	const FVector Knot = Around(Look(Reaches, Belt, KnotTurn) + 3.0, KnotTurn, Belt);
	const FVector Away = FVector(Knot.X, Knot.Y, 0.0).GetSafeNormal(), Aside = FVector::CrossProduct(FVector::UpVector, Away);
	Bead(Sheets[Hide], Knot, Aside, 3.0, 2.5, ThongPale, TunicHold(Knot));
	for (int32 End = 0; End < 3; ++End)
	{
		const double Long = End == 0 ? 24.0 : End == 1 ? 19.0 : 14.5, Lean = End - 0.9;
		TArray<FVector> Line;
		for (int32 Step = 0; Step < 11; ++Step)
		{
			const double T = Step / 10.0;
			Line.Add(Knot + FVector(0.0, 0.0, -0.8 - T * Long) + Aside * Lean * (0.5 + 1.7 * T) + Away * (0.3 + 0.10 * Long * T * T));
		}
		const FHold Hanging = TunicHold(Knot);
		Cord(Sheets[Hide], Line, 0.72, false, [End](int32 Step) { return Shaded(End == 1 ? ThongDark : ThongPale, 0.95 + 0.12 * FMath::Sin(Step * 2.1 + End)); }, [Hanging](const FVector&) { return Hanging; });
		Bead(Sheets[Bone], Line.Last() + FVector(0.0, 0.0, -0.7), FVector::UpVector, 2.5, 1.15, BoneColor, Hanging);
	}

	// The cape: longer in front and behind than over the arms.
	double Lower[Turns];
	for (int32 Turn = 0; Turn < Turns; ++Turn)
	{
		const FVector Way = Around(1.0, Turn, 0.0);
		Lower[Turn] = (0.706 - 0.030 * FMath::Pow(FMath::Abs(Way.X), 3.0) - 0.016 * Way.Y * Way.Y) * H + 0.8 * Cloudy(Around(30.0, Turn, 20.0), 13.0);
	}
	Drape(Lower, 1.0, 1.9, 0.8);
	constexpr int32 Finer = 2;
	FWeave Cape;
	Cape.Rows = (CoverRows - 1) * Finer + 1;
	Cape.Columns = Turns * Finer;
	Cape.bInside = true;
	Cape.Point = [this](int32 Row, int32 Column) { return CoverAt(Row / static_cast<double>(Finer), Column / static_cast<double>(Finer)); };
	Cape.Paint = [&Cape](const FVector& Point, int32 Row, int32 Column)
	{
		const double U = Row / (Cape.Rows - 1.0), Angle = Column * UE_DOUBLE_TWO_PI / Cape.Columns;
		const double Behind = FMath::Max(-FMath::Cos(Angle), 0.0);
		FLinearColor Color = Mixed(DeerColor, DeerDark, 0.28 + 0.8 * Cloudy(Point, 9.0) + 0.55 * FMath::Pow(Behind, 10.0));
		Color = Mixed(Color, DressColor, 0.45 * Soft(0.80, 1.0, U));
		// Spots in uneven rows, as on a fawn.
		constexpr int32 Round = 24;
		const double Across = Angle / UE_DOUBLE_TWO_PI * Round, Down = U * 6.6;
		double Spot = 0.0;
		for (int32 R = FMath::FloorToInt32(Down) - 1; R <= FMath::FloorToInt32(Down) + 1; ++R)
		{
			for (int32 C = FMath::FloorToInt32(Across) - 1; C <= FMath::FloorToInt32(Across) + 2; ++C)
			{
				const int32 Which = (C + Round) % Round;
				const double X = C + 0.5 * (R & 1) + 0.50 * (Chance(Which, R, 1.0) - 0.5), Y = R + 0.5 + 0.50 * (Chance(Which, R, 2.0) - 0.5);
				const double Far = FVector2D((Across - X) * 5.4, (Down - Y) * 4.6).Size(), Size = 0.75 + 0.75 * Chance(Which, R, 3.0);
				Spot = FMath::Max(Spot, Chance(Which, R, 4.0) < 0.16 ? 0.0 : Soft(Size + 0.45, Size - 0.25, Far));
			}
		}
		Color = Mixed(Color, DeerSpot, 0.85 * Spot * Soft(0.10, 0.22, U) * Soft(0.98, 0.90, U));
		return Shaded(Color, (Row >= Cape.Rows - 2 ? 0.82 : 1.0) + 0.20 * Cloudy(Point, 2.0));
	};
	Cape.Hold = OnCape;
	Weave(Sheets[Hide], Cape);
	TArray<FVector> Edge;
	for (int32 Turn = 0; Turn < Turns; ++Turn)
	{
		Edge.Add(Cover[(CoverRows - 1) * Turns + Turn]);
	}
	Fringe(Edge, 130, 2.6, 3.9, 0.75, Mixed(DeerDark, DressDark, 0.5), DressColor, true);

	// A collar of winter hare, and a bone pin that closes the cape in front.
	constexpr double CollarEnd = 0.20;
	Tuft(3200, 0.0, CollarEnd, 2.0, 3.5, DownDark, DownLight);
	for (int32 Row = 0; Row < CoverRows; ++Row)
	{
		CoverThick[Row] = FMath::Lerp(2.1, 0.7, Soft(CollarEnd, CollarEnd + 0.15, Row / (CoverRows - 1.0)));
	}
	const double PinRow = 0.36 * (CoverRows - 1.0);
	const FVector Chest = CoverAt(PinRow, 0.0);
	const FVector Out = FVector::CrossProduct(CoverAt(PinRow + 1.0, 0.0) - Chest, FVector::YAxisVector).GetSafeNormal(1e-4, FVector::XAxisVector);
	Bead(Sheets[Bone], Chest + Out * 1.15, FVector(0.0, 1.0, 0.16).GetSafeNormal(), 7.0, 1.2, BoneColor, MantleHold(Chest));
	for (int32 Side = -1; Side <= 1; Side += 2)
	{
		TArray<FVector> Line;
		for (int32 Step = 0; Step < 9; ++Step)
		{
			const double T = Step / 8.0;
			Line.Add(CoverAt(PinRow + 0.55 * FMath::Sin(T * UE_DOUBLE_TWO_PI), Side * (2.6 - 2.1 * FMath::Sin(T * UE_DOUBLE_PI))) + Out * (0.25 + 1.45 * FMath::Sin(T * UE_DOUBLE_PI)));
		}
		Cord(Sheets[Hide], Line, 0.55, false, [](int32 Step) { return Shaded(ThongDark, 1.0 + 0.2 * FMath::Sin(Step * 2.0)); }, OnCape);
	}
}

// The front of her shoes, and the thongs that hold the strips around the shins.
void FRadiciCharacter::SewShoes()
{
	const double H = Tall;
	const int32 Rows = Calves.Num() / (2 * LegTurns);
	for (int32 Side = 0; Side < 2; ++Side)
	{
		const ERadiciBone Bone = Side ? ERadiciBone::FootR : ERadiciBone::FootL;
		const FVector Ankle = Puppet.RestJoint(Bone);
		const double Inner = Side ? -1.0 : 1.0;
		FWeave Front;
		Front.Rows = 20;
		Front.Columns = 24;
		Front.Point = [&](int32 Row, int32 Column)
		{
			// It starts inside the shoe, covers its edge, then closes around the toes.
			const double T = Row / 19.0, Ring = Column / 24.0 * UE_DOUBLE_TWO_PI;
			const double Close = T > 0.66 ? FMath::Sqrt(FMath::Max(1.0 - FMath::Square((T - 0.66) / 0.34), 0.0)) : 1.0;
			const double Half = FMath::Lerp(FMath::Lerp(0.0265, 0.0318, Soft(0.03, 0.26, T)), 0.0325, Soft(0.3, 0.6, T)) * H * FMath::Lerp(1.0, Close, 0.94);
			const double Top = FMath::Lerp(FMath::Lerp(0.0240, 0.0310, Soft(0.03, 0.26, T)), 0.0215, Soft(0.26, 0.86, T)) * H;
			const double Up = FMath::Cos(Ring), Aside = FMath::Sin(Ring);
			const double Flat = FMath::Sign(Up) * FMath::Pow(FMath::Abs(Up), 0.72);
			// Gathered in small folds over the toes.
			const double Gather = 1.0 + 0.035 * Soft(0.62, 0.80, T) * Soft(1.0, 0.90, T) * FMath::Cos(Column * UE_DOUBLE_PI) * FMath::Max(Up, 0.0);
			const double Ahead = FootLong * (FMath::Lerp(0.34, 0.84, T) + 0.030 * T * Aside * Inner);
			return FVector(Ankle.X + Ahead, Ankle.Y + Half * Aside, 0.05 + Top * Gather * (0.5 + 0.5 * Flat * Close));
		};
		Front.Paint = [](const FVector& Point, int32 Row, int32 Column)
		{
			const double T = Row / 19.0;
			// A seam along the top and around the toes.
			const bool bSeam = (Column == 0 && T < 0.64) || (Row == 12 && (Column < 7 || Column > 17));
			return Shaded(ShoePaint(Point), bSeam ? 0.62 : 1.0);
		};
		Front.Hold = [Bone](const FVector&) { return FHold::On(Bone); };
		Weave(Sheets[Hide], Front);

		// How far the wrapped leg reaches, without holes where the mesh has no point.
		const auto Reach = [&](double Z, double Angle)
		{
			const int32 Row = FMath::RoundToInt32(Z / RowSize), Turn = FMath::RoundToInt32(Angle / UE_DOUBLE_TWO_PI * LegTurns);
			double Most = 0.0;
			for (int32 R = Row - 1; R <= Row + 1; ++R)
			{
				for (int32 T = Turn - 1; T <= Turn + 1; ++T)
				{
					Most = FMath::Max(Most, Calves[(Side * Rows + FMath::Clamp(R, 0, Rows - 1)) * LegTurns + (T % LegTurns + LegTurns) % LegTurns]);
				}
			}
			return Most;
		};
		const auto Place = [&](double Z, double Angle, double Off) { return ShinAt(Side, Z) + FVector(FMath::Cos(Angle), FMath::Sin(Angle), 0.0) * (Reach(Z, Angle) + Off); };
		const auto Hold = [this](const FVector& Point) { return HoldOf(Point); };
		const auto Paint = [](int32 Step) { return Shaded(ThongDark, 1.0 + 0.25 * FMath::Sin(Step * 1.7)); };
		const double Low = 0.066 * H, High = WrapTop - 1.4;
		for (int32 Way = 0; Way < 2; ++Way)
		{
			TArray<FVector> Line;
			for (int32 Step = 0; Step <= 54; ++Step)
			{
				const double T = Step / 54.0;
				Line.Add(Place(FMath::Lerp(Low, High, T), (Way ? -1.0 : 1.0) * UE_DOUBLE_TWO_PI * 2.0 * T + UE_DOUBLE_PI, 0.95 + 0.12 * Way));
			}
			Cord(Sheets[Hide], Line, 0.62, false, Paint, Hold);
		}
		for (const double Z : {Low, High, High + 0.7})
		{
			TArray<FVector> Line;
			for (int32 Step = 0; Step < 26; ++Step)
			{
				Line.Add(Place(Z, Step / 26.0 * UE_DOUBLE_TWO_PI, 1.0));
			}
			Cord(Sheets[Hide], Line, 0.66, true, Paint, Hold);
		}
		const FVector Tie = Place(High + 0.3, Side ? 0.9 : -0.9, 1.3);
		Bead(Sheets[Hide], Tie, FVector::UpVector, 1.9, 1.7, ThongDark, HoldOf(Tie));
	}
}
