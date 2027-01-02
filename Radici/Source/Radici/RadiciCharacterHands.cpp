#include "RadiciCharacter.h"

#include "RadiciPaint.h"

using namespace RadiciPaint;

// Hands with fingers: the core's are still two rounded boxes. Relaxed, half closed.
void FRadiciCharacter::ShapeHands()
{
	const double Slim = bElf ? 0.88 : 1.0;
	for (int32 Side = 0; Side < 2; ++Side)
	{
		const ERadiciBone Bone = Side ? ERadiciBone::HandR : ERadiciBone::HandL;
		const FVector Wrist = Puppet.RestJoint(Bone);
		const double Long = FVector::Distance(Fingertips[Side], Wrist);
		const FVector Down = (Fingertips[Side] - Wrist) / Long;
		const FVector Fore = (FVector::XAxisVector - Down * Down.X).GetSafeNormal();           // where the thumb is
		const FVector Inside = (FVector(0.0, Side ? -1.0 : 1.0, 0.0) - Down * Down.Y * (Side ? -1.0 : 1.0)).GetSafeNormal();  // the palm
		const FVector Palm = (Inside - Fore * FVector::DotProduct(Inside, Fore)).GetSafeNormal();
		const double Cuffed = FMath::Clamp(Wrists[Side] / Long + 0.006 - 0.112, 0.008, 0.09);

		FWeave Part;
		Part.Tile = 100.0;
		Part.Hold = [this, Side](const FVector& Point) { return HoldOf(Point, Side + 1); };
		Part.Paint = [&](const FVector& Point, int32, int32)
		{
			// At the wrist the same color as the arm.
			const double Past = FVector::DotProduct(Point - Wrist, Down);
			const double Dusty = Grime * (0.30 + 0.9 * Cloudy(Point, 3.0) + 0.28 * Soft(0.55 * Long, Long, Past));
			return Mixed(Weathered(SkinColor, Point, 0.0, Grime), Mixed(Shaded(SkinColor, 0.95 + 0.25 * Cloudy(Point, 2.2)), Dirt, Dusty * 0.55), Soft(0.05 * Long, 0.50 * Long, Past));
		};
		Part.Rows = 15;
		Part.Columns = 16;
		Part.Point = [&](int32 Row, int32 Column)
		{
			const double T = Row / 14.0;
			const double Ring = Column / 16.0 * UE_DOUBLE_TWO_PI;
			const double Close = T > 0.88 ? FMath::Sqrt(FMath::Max(1.0 - FMath::Square((T - 0.88) / 0.12), 0.0)) : 1.0;
			// It starts inside the arm, covers the edge of its skin, then opens into the palm.
			const double Cuff = Cuffed * FMath::Exp(-FMath::Square((T - 0.20) / (T < 0.20 ? 0.10 : 0.10 + Cuffed)));
			const double Wide = (FMath::Lerp(0.112, 0.212 * FMath::Lerp(1.0, Slim, 0.6), Soft(0.22, 0.70, T)) + Cuff) * Close, Thick = (FMath::Lerp(0.112, 0.078 * Slim, Soft(0.22, 0.62, T)) + Cuff) * Close;
			const double Ahead = FMath::Cos(Ring), Across = FMath::Sin(Ring);
			const auto Square = [](double X) { return FMath::Sign(X) * FMath::Pow(FMath::Abs(X), 0.82); };
			const FVector E2 = FVector::CrossProduct(Fore, Down);
			return Wrist + Down * Long * FMath::Lerp(-0.25, 0.545, T) + Fore * Long * (Wide * Square(Ahead) + 0.012 * T) + E2 * Long * Thick * Square(Across);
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
			FVector At = Wrist + Down * Long * Finger.From + Fore * Long * Finger.Aside * (bThumb ? 1.0 : FMath::Lerp(1.0, Slim, 0.6));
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
				const double Thick = Long * Finger.Thick * Slim * (1.0 - 0.26 * T + Knuckles) * Tip;
				const FVector E1 = FVector::CrossProduct(Way[Row], FVector::CrossProduct(In, Way[Row])).GetSafeNormal();
				const FVector E2 = FVector::CrossProduct(E1, Way[Row]);
				return Middle[Row] + (E1 * FMath::Cos(Ring) * 0.94 + E2 * FMath::Sin(Ring)) * Thick;
			};
			const auto Plain = Part.Paint;
			Part.Paint = [&](const FVector& Point, int32 Row, int32 Column)
			{
				// Nails, on the back of the last joint.
				const bool bNail = (Row == Steps - 2 || Row == Steps - 3) && Column >= 4 && Column <= 6;
				return bNail ? Mixed(SkinColor, FLinearColor(0.80f, 0.70f, 0.60f), 0.5) : Plain(Point, Row, Column);
			};
			Part.Hold = [Bone](const FVector&) { return FHold::On(Bone); };
			Weave(Sheets[Skin], Part);
			Part.Paint = Plain;
		}
	}
}

// The front of bare feet, with toes: the core's feet end in a point.
void FRadiciCharacter::ShapeFeet()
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
		Part.Hold = [Bone](const FVector&) { return FHold::On(Bone); };
		Part.Paint = [&](const FVector& Point, int32, int32) { return Weathered(SkinColor, Point, 0.45 * Soft(0.075 * H, 0.0, Point.Z), Grime); };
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
				return bNail ? Mixed(SkinColor, FLinearColor(0.72f, 0.62f, 0.52f), 0.5) : Shaded(Plain(Point, Row, Column), 0.72 + 0.28 * Soft(0.25, 0.60, Row / (Steps - 1.0)));
			};
			Weave(Sheets[Skin], Part);
			Part.Paint = Plain;
		}
	}
}
