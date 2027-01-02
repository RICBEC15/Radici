#include "RadiciPuppet.h"

namespace
{
	constexpr int32 Id(ERadiciBone Bone)
	{
		return static_cast<int32>(Bone);
	}

	const TCHAR* const BoneNames[RadiciBoneCount] = {
		TEXT("root"), TEXT("pelvis"), TEXT("spine"), TEXT("chest"), TEXT("neck"), TEXT("head"),
		TEXT("upperarm_l"), TEXT("forearm_l"), TEXT("hand_l"), TEXT("thigh_l"), TEXT("shin_l"), TEXT("foot_l"),
		TEXT("upperarm_r"), TEXT("forearm_r"), TEXT("hand_r"), TEXT("thigh_r"), TEXT("shin_r"), TEXT("foot_r"),
		TEXT("jaw"), TEXT("tail1"), TEXT("tail2")};
	const int32 BoneParents[RadiciBoneCount] = {
		-1, Id(ERadiciBone::Root), Id(ERadiciBone::Pelvis), Id(ERadiciBone::Spine), Id(ERadiciBone::Chest), Id(ERadiciBone::Neck),
		Id(ERadiciBone::Chest), Id(ERadiciBone::UpperArmL), Id(ERadiciBone::ForearmL), Id(ERadiciBone::Pelvis), Id(ERadiciBone::ThighL), Id(ERadiciBone::ShinL),
		Id(ERadiciBone::Chest), Id(ERadiciBone::UpperArmR), Id(ERadiciBone::ForearmR), Id(ERadiciBone::Pelvis), Id(ERadiciBone::ThighR), Id(ERadiciBone::ShinR),
		Id(ERadiciBone::Head), Id(ERadiciBone::Pelvis), Id(ERadiciBone::Tail1)};

	double Soft(double From, double To, double X)
	{
		return FMath::SmoothStep(From, To, X);
	}

	// Degrees: forward (the top goes to +X), to the right (the top goes to +Y), turned to the right.
	FQuat Bent(const FVector& Degrees)
	{
		return FQuat(FVector::ZAxisVector, FMath::DegreesToRadians(Degrees.Z)) * FQuat(FVector::XAxisVector, -FMath::DegreesToRadians(Degrees.Y)) *
			FQuat(FVector::YAxisVector, FMath::DegreesToRadians(Degrees.X));
	}

	// The way a limb points and the way its joint faces, as a rotation.
	FQuat FrameOf(const FVector& Along, const FVector& Facing)
	{
		return FRotationMatrix::MakeFromZX(-Along, Facing).ToQuat();
	}

	// A limb hanging down has its knee in front of it; the same limb pointing forward has it above.
	FVector KneeSide(const FVector& Along)
	{
		return FVector(-Along.Z, 0.0, Along.X);
	}

	// Bends a limb of two parts so that it ends at Target, or as near as it gets. Returns the joint in the middle.
	FVector BendTo(const FVector& Start, FVector& Target, double First, double Second, const FVector& Facing)
	{
		FVector To = Target - Start;
		double Far = FMath::Max(To.Size(), 1.0);
		const double Longest = (First + Second) * 0.998, Shortest = FMath::Abs(First - Second) * 1.05 + 1.0;
		const double Kept = FMath::Clamp(Far, Shortest, Longest);
		To *= Kept / Far;
		Far = Kept;
		Target = Start + To;
		const FVector Along = To / Far;
		const double Ahead = (First * First - Second * Second + Far * Far) / (2.0 * Far);
		const double Out = FMath::Sqrt(FMath::Max(First * First - Ahead * Ahead, 0.0));
		FVector Side = Facing - Along * FVector::DotProduct(Facing, Along);
		if (!Side.Normalize(1e-4))
		{
			Side = KneeSide(Along);
		}
		return Start + Along * Ahead + Side * Out;
	}
}

const TCHAR* RadiciBoneName(int32 Bone)
{
	return BoneNames[Bone];
}

int32 RadiciBoneParent(int32 Bone)
{
	return BoneParents[Bone];
}

// Everything a pose is made of. Only positions and angles, so two poses can be mixed number by number.
struct FRadiciPuppet::FStance
{
	FVector Pelvis = FVector::ZeroVector;  // moved this much from where it rests
	FVector Bend[5] = {FVector::ZeroVector, FVector::ZeroVector, FVector::ZeroVector, FVector::ZeroVector, FVector::ZeroVector};  // pelvis, spine, chest, neck, head; each on top of the one before
	FVector Ankle[2] = {FVector::ZeroVector, FVector::ZeroVector};
	FVector Sole[2] = {FVector::ZeroVector, FVector::ZeroVector};  // degrees: toes up, unused, toes out
	FVector Arm[2] = {FVector::ZeroVector, FVector::ZeroVector};   // degrees: forward, away from the body, elbow
	FVector Hand[2] = {FVector::ZeroVector, FVector::ZeroVector};  // where the wrist goes instead...
	double Reach[2] = {0.0, 0.0};                                  // ...this much
	double KneesOut = 4.0;                                         // degrees
	double Level = 1.0;                                            // how much the head keeps looking ahead whatever the back does

	static FStance Mix(const FStance& A, const FStance& B, double T)
	{
		if (T <= 0.0)
		{
			return A;
		}
		if (T >= 1.0)
		{
			return B;
		}
		FStance Out;
		Out.Pelvis = FMath::Lerp(A.Pelvis, B.Pelvis, T);
		for (int32 Index = 0; Index < 5; ++Index)
		{
			Out.Bend[Index] = FMath::Lerp(A.Bend[Index], B.Bend[Index], T);
		}
		for (int32 Side = 0; Side < 2; ++Side)
		{
			Out.Ankle[Side] = FMath::Lerp(A.Ankle[Side], B.Ankle[Side], T);
			Out.Sole[Side] = FMath::Lerp(A.Sole[Side], B.Sole[Side], T);
			Out.Arm[Side] = FMath::Lerp(A.Arm[Side], B.Arm[Side], T);
			Out.Reach[Side] = FMath::Lerp(A.Reach[Side], B.Reach[Side], T);
			// A place only counts for the pose that reaches for it.
			const double WeightA = A.Reach[Side] * (1.0 - T), WeightB = B.Reach[Side] * T;
			Out.Hand[Side] = WeightA + WeightB > 1e-6 ? (A.Hand[Side] * WeightA + B.Hand[Side] * WeightB) / (WeightA + WeightB) : FVector::ZeroVector;
		}
		Out.KneesOut = FMath::Lerp(A.KneesOut, B.KneesOut, T);
		Out.Level = FMath::Lerp(A.Level, B.Level, T);
		return Out;
	}
};

void FRadiciPuppet::SetRest(const FVector (&Joints)[RadiciBoneCount], double InHeight, bool bInAnimal)
{
	for (int32 Bone = 0; Bone < RadiciBoneCount; ++Bone)
	{
		Rest[Bone] = Places[Bone] = Joints[Bone];
		Moves[Bone] = FTransform::Identity;
	}
	Height = InHeight;
	bAnimal = bInAnimal;
	Leg = FMath::Max(FVector::Distance(Rest[Id(ERadiciBone::ThighL)], Rest[Id(ERadiciBone::ShinL)]) + FVector::Distance(Rest[Id(ERadiciBone::ShinL)], Rest[Id(ERadiciBone::FootL)]), 1.0);
	// Nobody breathes in step with anybody else.
	Seconds = FMath::Frac(InHeight * 7.31 + Joints[Id(ERadiciBone::HandL)].X) * 20.0;
}

double FRadiciPuppet::StrideOf(double Speed) const
{
	const double Scale = bAnimal ? Leg / 50.0 : Height / 172.0;
	return bAnimal ? 78.0 * Scale + 0.32 * Speed : 80.0 * Scale + 0.467 * Speed * FMath::Sqrt(Scale);
}

void FRadiciPuppet::Ease(float DeltaSeconds)
{
	const auto Towards = [DeltaSeconds](float& Value, float Wanted, float Rate)
	{
		Value = FMath::FInterpTo(Value, Wanted, DeltaSeconds, Rate);
	};
	Towards(Now.Speed, Action.Speed, 9.0f);
	Towards(Now.Crouch, Action.Crouch, 7.0f);
	Towards(Now.Work, Action.Work, 5.0f);
	Towards(Now.Build, Action.Build, 6.0f);
	Towards(Now.Dig, Action.Dig, 5.0f);
	Towards(Now.Sit, Action.Sit, 3.5f);
	Towards(Now.Cold, Action.Cold, 2.0f);
	Towards(Now.Alert, Action.Alert, 6.0f);
	Now.Limp = Action.Limp;
	Now.Lie = Action.Lie;
	Now.Rise = Action.Rise;
	for (int32 Side = 0; Side < 2; ++Side)
	{
		Now.Hand[Side] = Now.Reach[Side] < 0.02f ? Action.Hand[Side] : FMath::VInterpTo(Now.Hand[Side], Action.Hand[Side], DeltaSeconds, 10.0f);
		Towards(Now.Reach[Side], Action.Reach[Side], 5.0f);
	}
	double Yaw = 0.0, Pitch = -4.0;
	if (Action.bLook)
	{
		const FVector To = Action.Look - Rest[Id(ERadiciBone::Head)];
		Yaw = FMath::Clamp(FMath::RadiansToDegrees(FMath::Atan2(To.Y, To.X)), -75.0, 75.0);
		Pitch = FMath::Clamp(FMath::RadiansToDegrees(FMath::Atan2(To.Z, FVector2D(To.X, To.Y).Size())), -50.0, 30.0);
	}
	LookYaw = FMath::FInterpTo(LookYaw, Yaw, static_cast<double>(DeltaSeconds), 4.0);
	LookPitch = FMath::FInterpTo(LookPitch, Pitch, static_cast<double>(DeltaSeconds), 4.0);
}

void FRadiciPuppet::Snap()
{
	Ease(1000.0f);
}

void FRadiciPuppet::Continue(const FRadiciPuppet& Other)
{
	Action = Other.Action;
	Now = Other.Now;
	LookYaw = Other.LookYaw;
	LookPitch = Other.LookPitch;
	Phase = Other.Phase;
	Seconds = Other.Seconds;
	Solve(bAnimal ? Animal() : Person());
}

void FRadiciPuppet::Update(float DeltaSeconds)
{
	if (!IsReady())
	{
		return;
	}
	DeltaSeconds = FMath::Clamp(DeltaSeconds, 0.0f, 0.1f);
	Seconds += DeltaSeconds;
	Ease(DeltaSeconds);

	Landed = 0;
	if (Now.Speed > 4.0f)
	{
		const double Before = Phase;
		Phase += UE_DOUBLE_TWO_PI * Now.Speed * DeltaSeconds / StrideOf(Now.Speed);
		Landed = FMath::FloorToInt32(Phase / UE_DOUBLE_PI) - FMath::FloorToInt32(Before / UE_DOUBLE_PI);
		if (Phase > UE_DOUBLE_TWO_PI)
		{
			Phase = FMath::Fmod(Phase, UE_DOUBLE_TWO_PI);
		}
	}
	else
	{
		Phase = 0.35 * UE_DOUBLE_PI;
	}
	Solve(bAnimal ? Animal() : Person());
}

// Feet first: each one stands still on the ground while the body passes over it, then swings forward.
FRadiciPuppet::FStance FRadiciPuppet::Gait(double Speed) const
{
	FStance Out;
	const double Stride = StrideOf(Speed);
	const double Duty = FMath::Clamp(0.96 * Leg / Stride, 0.24, 0.62);  // the part of a step spent on the ground
	const double Run = 1.0 - Soft(0.36, 0.54, Duty);
	const double Half = FMath::Min(Stride * Duty * 0.5, 0.48 * Leg);
	const double Lift = Height * FMath::Lerp(0.040, 0.150, Run);
	const double HeelUp = Height * 0.055;
	const double ToesUp = FMath::Lerp(17.0, 6.0, Run), ToesDown = FMath::Lerp(36.0, 46.0, Run);
	for (int32 Side = 0; Side < 2; ++Side)
	{
		const double Part = FMath::Frac(Phase / UE_DOUBLE_TWO_PI + Side * 0.5);
		double X, Z, Toes;
		if (Part < Duty)
		{
			const double T = Part / Duty;
			const double Off = Soft(0.55, 1.0, T);
			X = FMath::Lerp(Half, -Half, T) + HeelUp * 0.45 * Off;
			Z = HeelUp * Off;
			Toes = ToesUp * (1.0 - Soft(0.0, 0.2, T)) - ToesDown * Off;
		}
		else
		{
			const double T = (Part - Duty) / (1.0 - Duty);
			X = FMath::Lerp(-Half + HeelUp * 0.45, Half, Soft(0.0, 1.0, T));
			Z = HeelUp * (1.0 - Soft(0.0, 0.5, T)) + Lift * FMath::Sin(UE_DOUBLE_PI * FMath::Pow(T, 0.8));
			Toes = FMath::Lerp(-ToesDown, ToesUp, Soft(0.15, 0.95, T));
		}
		Out.Ankle[Side] = Rest[Id(Side ? ERadiciBone::FootR : ERadiciBone::FootL)] + FVector(X, 0.0, Z);
		Out.Ankle[Side].Y *= FMath::Lerp(0.85, 0.55, Run);  // the faster, the narrower
		Out.Sole[Side] = FVector(Toes, 0.0, 5.0);
		const double Swing = (Side ? 1.0 : -1.0) * FMath::Cos(Phase);
		Out.Arm[Side] = FVector(FMath::Lerp(4.0, -11.0, Run) + Swing * FMath::Lerp(21.0, 33.0, Run), FMath::Max(FMath::Lerp(8.0, 13.0, Run), ArmsOut - 1.0), FMath::Lerp(18.0, 88.0, Run) + 9.0 * Swing);
	}
	const double MidStep = FMath::Cos(2.0 * (Phase - UE_DOUBLE_PI * Duty));
	Out.Pelvis = FVector(0.0, 0.010 * Height * FMath::Sin(Phase - UE_DOUBLE_PI * Duty + UE_DOUBLE_HALF_PI) * -1.0 * (1.0 - Run),
		-(Leg - FMath::Sqrt(FMath::Max(Leg * Leg - FMath::Square(0.84 * Half), 1.0))) + Height * FMath::Lerp(0.008 * MidStep - 0.002, -0.020 * MidStep, Run));
	const double Turn = FMath::Cos(Phase) * FMath::Lerp(6.0, 9.0, Run);
	const double Tilt = FMath::Sin(Phase - UE_DOUBLE_PI * Duty + UE_DOUBLE_HALF_PI) * 2.5;
	Out.Bend[0] = FVector(FMath::Lerp(2.0, 7.0, Run), Tilt, Turn);
	Out.Bend[1] = FVector(FMath::Lerp(1.5, 4.0, Run), -Tilt, -Turn * 0.9);
	Out.Bend[2] = FVector(FMath::Lerp(1.5, 3.0, Run), 0.0, -Turn);
	return Out;
}

FRadiciPuppet::FStance FRadiciPuppet::Person() const
{
	const double H = Height;
	const double Breath = FMath::Sin(Seconds * UE_DOUBLE_TWO_PI / 3.9);
	const double Sway = FMath::Sin(Seconds * UE_DOUBLE_TWO_PI / 7.3);
	const double Busy = FMath::Sin(Seconds * 5.2), Busy2 = FMath::Cos(Seconds * 5.2);
	const FVector RestFoot[2] = {Rest[Id(ERadiciBone::FootL)], Rest[Id(ERadiciBone::FootR)]};
	const FVector Down(0.0, 0.0, -1.0);

	FStance Stand;
	Stand.Pelvis = FVector(0.0, 0.007 * H * Sway, -0.006 * H);
	Stand.Bend[0] = FVector(1.0, 0.8 * Sway, 0.0);
	Stand.Bend[1] = FVector(2.0 + 0.5 * Breath, -0.8 * Sway, 0.0);
	Stand.Bend[2] = FVector(2.0 - 1.1 * Breath, 0.0, 0.0);
	for (int32 Side = 0; Side < 2; ++Side)
	{
		Stand.Ankle[Side] = RestFoot[Side] + FVector(Side ? -0.018 * H : 0.018 * H, 0.0, 0.0);
		Stand.Sole[Side] = FVector(0.0, 0.0, 9.0);
		Stand.Arm[Side] = FVector(4.0 + 1.2 * Sway, FMath::Max(9.0, ArmsOut) + 0.8 * Breath, 15.0);
	}

	const double Moving = Soft(6.0, 60.0, Now.Speed);
	FStance Out = Moving > 0.0 ? FStance::Mix(Stand, Gait(FMath::Max(Now.Speed, 40.0f)), Moving) : Stand;

	if (Now.Limp > 0.0f && Moving > 0.0)
	{
		// The bad leg takes a short step and the body dips towards it.
		const double OnBadLeg = FMath::Max(0.0, FMath::Sin(Phase + 0.35)) * Now.Limp * Moving;
		Out.Pelvis.Z -= 0.022 * H * OnBadLeg;
		Out.Bend[0].Y -= 7.0 * OnBadLeg;
		Out.Bend[1].X += 5.0 * Now.Limp;
		Out.Ankle[0].X *= 1.0 - 0.35 * Now.Limp;
	}
	if (Now.Crouch > 0.001f)
	{
		const double C = Now.Crouch;
		Out.Pelvis += FVector(-0.045, 0.0, -0.155) * H * C;
		Out.Bend[0].X += 24.0 * C;
		Out.Bend[1].X += 13.0 * C;
		Out.Bend[2].X += 8.0 * C;
		Out.KneesOut += 9.0 * C;
		for (int32 Side = 0; Side < 2; ++Side)
		{
			Out.Ankle[Side].X += (Side ? -0.085 : 0.085) * H * C * (1.0 - Moving);
			Out.Ankle[Side].Y *= 1.0 + 0.35 * C;
			Out.Arm[Side] = FMath::Lerp(Out.Arm[Side], FVector(32.0 + (Out.Arm[Side].X - 4.0) * 0.5, 16.0, 78.0), C);
		}
	}
	if (Now.Cold > 0.001f)
	{
		const double C = Now.Cold * (1.0 - 0.45 * Moving) * (1.0 - Now.Crouch * 0.5);
		const double Shiver = FMath::Sin(Seconds * 61.0) * FMath::Max(0.0, FMath::Sin(Seconds * 1.7)) * 0.004 * H * C;
		Out.Bend[1].X += 7.0 * C;
		Out.Bend[2].X += 8.0 * C;
		FStance Folded = Out;
		const FVector Chest = Out.Pelvis + Rest[Id(ERadiciBone::Chest)];
		for (int32 Side = 0; Side < 2; ++Side)
		{
			Folded.Hand[Side] = Chest + FVector((Side ? 0.135 : 0.115) * H, (Side ? -0.035 : 0.035) * H + Shiver, (Side ? 0.015 : 0.045) * H + Shiver);
			Folded.Reach[Side] = 1.0;
		}
		Out = FStance::Mix(Out, Folded, C);
		Out.Pelvis.Y += Shiver;
	}
	if (Now.Build > 0.001f)
	{
		FStance At = Stand;
		At.Pelvis.Z = -0.03 * H;
		At.Bend[0].X = 6.0;
		At.Bend[1] = FVector(7.0, 2.0 * Busy, 3.0 * Busy);
		At.Ankle[0].X += 0.08 * H;
		At.Ankle[1].X -= 0.08 * H;
		for (int32 Side = 0; Side < 2; ++Side)
		{
			const double Beat = Side ? Busy : Busy2;
			At.Hand[Side] = FVector(0.27 + 0.03 * Beat, (Side ? 0.10 : -0.10), 0.60 + 0.06 * Beat) * H;
			At.Reach[Side] = 1.0;
		}
		Out = FStance::Mix(Out, At, Now.Build);
	}
	const double Low = FMath::Max(Now.Work, Now.Dig);
	if (Low > 0.001)
	{
		FStance At;
		const double Hip = Rest[Id(ERadiciBone::ThighL)].Z;
		At.Pelvis = FVector(-0.075 * H, 0.0, 0.245 * H - Hip);
		At.Bend[0].X = 24.0;
		At.Bend[1] = FVector(16.0, 0.0, 2.0 * Busy);
		At.Bend[2].X = 10.0;
		At.KneesOut = 17.0;
		At.Ankle[0] = RestFoot[0] + FVector(0.095 * H, -0.02 * H, 0.0);
		At.Ankle[1] = RestFoot[1] + FVector(-0.120 * H, 0.02 * H, 0.050 * H);
		At.Sole[0] = FVector(0.0, 0.0, 12.0);
		At.Sole[1] = FVector(-42.0, 0.0, 6.0);
		At.Level = 0.35;
		const double DigShare = Now.Dig / FMath::Max(static_cast<double>(Now.Dig) + Now.Work, 1e-3);
		// Digging: the stick goes in hard, comes out slowly.
		const double Turn = FMath::Frac(Seconds * 0.62);
		const double Push = Turn < 0.25 ? Soft(0.0, 0.25, Turn) : 1.0 - Soft(0.25, 1.0, Turn);
		for (int32 Side = 0; Side < 2; ++Side)
		{
			const double Beat = Side ? Busy : Busy2;
			const FVector Picking((0.26 + 0.022 * Beat) * H, (Side ? 0.055 : -0.055) * H, (0.045 + 0.018 * FMath::Max(Beat, 0.0)) * H);
			const FVector Digging((0.235 + 0.03 * Push) * H, (Side ? 0.030 : -0.015) * H, ((Side ? 0.37 : 0.26) - 0.10 * Push) * H);
			At.Hand[Side] = FMath::Lerp(Picking, Digging, DigShare);
			At.Reach[Side] = 1.0;
		}
		At.Bend[1].X += 7.0 * Push * DigShare;
		Out = FStance::Mix(Out, At, Low);
	}
	if (Now.Sit > 0.001f)
	{
		FStance At;
		At.Pelvis = FVector(-0.06 * H, 0.0, 0.085 * H - Rest[Id(ERadiciBone::ThighL)].Z);
		At.Bend[0].X = -14.0;
		At.Bend[1].X = 20.0 + 0.6 * Breath;
		At.Bend[2].X = 17.0 - 1.0 * Breath;
		At.KneesOut = 7.0;
		At.Level = 0.75;
		for (int32 Side = 0; Side < 2; ++Side)
		{
			At.Ankle[Side] = FVector(0.265 * H, RestFoot[Side].Y * 1.05, RestFoot[Side].Z);
			At.Sole[Side] = FVector(0.0, 0.0, 6.0);
			At.Hand[Side] = FVector(0.262 * H, (Side ? 0.030 : -0.030) * H, (Side ? 0.215 : 0.185) * H);  // around the shins
			At.Reach[Side] = 1.0;
		}
		Out = FStance::Mix(Out, At, Now.Sit);
	}
	if (Now.Lie > 0.001f)
	{
		Out = FStance::Mix(Out, LyingToStanding(Now.Rise), Now.Lie);
	}
	for (int32 Side = 0; Side < 2; ++Side)
	{
		if (Now.Reach[Side] > 0.001f)
		{
			FStance At = Out;
			At.Hand[Side] = Now.Hand[Side];
			At.Reach[Side] = 1.0;
			Out = FStance::Mix(Out, At, Now.Reach[Side]);
		}
	}

	// The head looks where it wants to, whatever the back is doing.
	const double Lean = Out.Bend[0].X + Out.Bend[1].X + Out.Bend[2].X;
	const double Turn = Out.Bend[0].Z + Out.Bend[1].Z + Out.Bend[2].Z;
	const double Nod = FMath::Clamp(-LookPitch - Lean, -62.0, 40.0) * Out.Level, Aside = (LookYaw - Turn) * Out.Level;
	Out.Bend[3] += FVector(Nod * 0.42, 0.0, Aside * 0.42);
	Out.Bend[4] += FVector(Nod * 0.58, 0.0, Aside * 0.58);
	return Out;
}

// Waking: flat on the back, up on the hands, over one knee, standing.
FRadiciPuppet::FStance FRadiciPuppet::LyingToStanding(double Way) const
{
	const double H = Height;
	const double Breath = FMath::Sin(Seconds * UE_DOUBLE_TWO_PI / 4.6);
	const FVector RestPelvis = Rest[Id(ERadiciBone::Pelvis)];
	const double Ankle = Rest[Id(ERadiciBone::FootL)].Z;
	const auto PelvisAt = [&](double X, double Z) { return FVector(X * H, 0.0, Z * H) - RestPelvis; };
	const auto Mirror = [](double Y, int32 Side) { return Side ? Y : -Y; };

	FStance Lying;
	Lying.Pelvis = PelvisAt(-0.555, 0.062);
	Lying.Bend[0].X = -89.0;
	Lying.Bend[1].X = 2.0 + 0.8 * Breath;
	Lying.Bend[2].X = 2.0 - 1.4 * Breath;
	Lying.Bend[3].X = 6.0;
	Lying.Bend[4].X = 5.0;
	Lying.Level = 0.0;
	Lying.KneesOut = 12.0;
	FStance SitUp = Lying, Knee = Lying, HalfUp = Lying, Up;
	for (int32 Side = 0; Side < 2; ++Side)
	{
		Lying.Ankle[Side] = FVector((Side ? -0.13 : -0.075) * H, Mirror(0.075, Side) * H, 0.040 * H);
		Lying.Sole[Side] = FVector(70.0, 0.0, 22.0);
		Lying.Hand[Side] = FVector(-0.56 * H, Mirror(0.205, Side) * H, 0.035 * H);
		Lying.Reach[Side] = 1.0;
	}
	SitUp.Pelvis = PelvisAt(-0.53, 0.075);
	SitUp.Bend[0].X = -24.0;
	SitUp.Bend[1].X = 17.0;
	SitUp.Bend[2].X = 12.0;
	SitUp.Level = 0.5;
	Knee.Pelvis = PelvisAt(-0.36, 0.27);
	Knee.Bend[0].X = 34.0;
	Knee.Bend[1].X = 18.0;
	Knee.Bend[2].X = 10.0;
	Knee.Level = 0.45;
	HalfUp.Pelvis = PelvisAt(-0.275, 0.445);
	HalfUp.Bend[0].X = 31.0;
	HalfUp.Bend[1].X = 15.0;
	HalfUp.Bend[2].X = 8.0;
	HalfUp.Level = 0.7;
	Up.Pelvis = PelvisAt(-0.25, 0.0) + FVector(0.0, 0.0, RestPelvis.Z - 0.008 * H);
	Up.Bend[1].X = 3.0;
	Up.Bend[2].X = 2.0 - 1.6 * Breath;
	for (int32 Side = 0; Side < 2; ++Side)
	{
		const double Foot = Rest[Id(Side ? ERadiciBone::FootR : ERadiciBone::FootL)].Y;
		SitUp.Ankle[Side] = FVector((Side ? -0.20 : -0.14) * H, Foot * 1.2, Ankle);
		SitUp.Sole[Side] = FVector(8.0, 0.0, 10.0);
		SitUp.Hand[Side] = FVector(-0.70 * H, Mirror(0.17, Side) * H, 0.035 * H);
		SitUp.Reach[Side] = 1.0;
		const FVector Feet(Side ? -0.47 * H : -0.215 * H, Foot * 1.1, Side ? Ankle + 0.05 * H : Ankle);
		Knee.Ankle[Side] = HalfUp.Ankle[Side] = Feet;
		Knee.Sole[Side] = HalfUp.Sole[Side] = FVector(Side ? -44.0 : 0.0, 0.0, 8.0);
		Knee.Hand[Side] = FVector(-0.045 * H, Mirror(0.115, Side) * H, 0.035 * H);
		Knee.Reach[Side] = 1.0;
		HalfUp.Hand[Side] = FVector(-0.11 * H, Mirror(0.075, Side) * H, 0.30 * H);  // a hand on the knee
		HalfUp.Reach[Side] = Side ? 0.3 : 1.0;
		HalfUp.Arm[Side] = FVector(22.0, 12.0, 40.0);
		Up.Ankle[Side] = FVector((Side ? -0.27 : -0.235) * H, Foot, Ankle);
		Up.Sole[Side] = FVector(0.0, 0.0, 9.0);
		Up.Arm[Side] = FVector(4.0, 10.0, 15.0);
	}
	const double Keys[] = {0.10, 0.36, 0.62, 0.80, 0.97};
	const FStance* const Stances[] = {&Lying, &SitUp, &Knee, &HalfUp, &Up};
	for (int32 Index = 0; Index < 4; ++Index)
	{
		if (Way < Keys[Index + 1])
		{
			return FStance::Mix(*Stances[Index], *Stances[Index + 1], Soft(Keys[Index], Keys[Index + 1], Way));
		}
	}
	return Up;
}

// Four legs. The front ones are the arms of the skeleton, and always stand on something.
FRadiciPuppet::FStance FRadiciPuppet::Animal() const
{
	FStance Out;
	const double Speed = Now.Speed;
	const double Moving = Soft(6.0, 50.0, Speed);
	const double Stride = StrideOf(FMath::Max(Speed, 40.0));
	const double Duty = FMath::Clamp(1.15 * Leg / Stride, 0.30, 0.64);
	const double Run = Soft(330.0, 560.0, Speed);
	const double Breath = FMath::Sin(Seconds * UE_DOUBLE_TWO_PI / FMath::Lerp(2.6, 0.9, Run));
	const double Half = FMath::Min(Stride * Duty * 0.5, 0.52 * Leg);
	const double Lift = Leg * FMath::Lerp(0.16, 0.34, Run);
	// Hind left, hind right, front left, front right: a walk puts them down one after the other, a gallop in pairs.
	const double Walk[] = {0.0, 0.5, 0.25, 0.75}, Gallop[] = {0.0, 0.12, 0.47, 0.60};
	for (int32 Foot = 0; Foot < 4; ++Foot)
	{
		const int32 Side = Foot % 2;
		const double Part = FMath::Frac(Phase / UE_DOUBLE_TWO_PI + FMath::Lerp(Walk[Foot], Gallop[Foot], Run));
		double X, Z, Toes;
		if (Part < Duty)
		{
			const double T = Part / Duty;
			X = FMath::Lerp(Half, -Half, T);
			Z = Leg * 0.05 * Soft(0.7, 1.0, T);
			Toes = -26.0 * Soft(0.6, 1.0, T);
		}
		else
		{
			const double T = (Part - Duty) / (1.0 - Duty);
			X = FMath::Lerp(-Half, Half, Soft(0.0, 1.0, T));
			Z = Leg * 0.05 * (1.0 - T) + Lift * FMath::Sin(UE_DOUBLE_PI * T);
			Toes = FMath::Lerp(-26.0, 4.0, T) - 34.0 * FMath::Sin(UE_DOUBLE_PI * T);
		}
		const FVector Step = FVector(X, 0.0, Z) * Moving;
		if (Foot < 2)
		{
			Out.Ankle[Side] = Rest[Id(Side ? ERadiciBone::FootR : ERadiciBone::FootL)] + Step;
			Out.Sole[Side] = FVector(Toes * Moving, 0.0, 0.0);
		}
		else
		{
			Out.Hand[Side] = Rest[Id(Side ? ERadiciBone::HandR : ERadiciBone::HandL)] + Step;
			Out.Reach[Side] = 1.0;
			Out.Arm[Side] = FVector(Toes * Moving, 0.0, 0.0);
		}
	}
	const double Beat = FMath::Sin(2.0 * Phase), Bound = FMath::Sin(Phase);
	Out.Pelvis = FVector(0.0, 0.0, -0.035 * Leg * Moving + Leg * (0.012 * Beat * (1.0 - Run) + 0.10 * Bound * Run) * Moving + 0.006 * Leg * Breath);
	// A positive bend puts the front of the animal down.
	Out.Bend[0] = FVector(-7.0 * Bound * Run, 0.0, 2.5 * FMath::Cos(Phase) * Moving * (1.0 - Run));
	Out.Bend[1] = FVector(7.0 * Bound * Run, 0.0, -2.5 * FMath::Cos(Phase) * Moving * (1.0 - Run));
	Out.Bend[2] = FVector(7.0 * Bound * Run + 0.5 * Breath, 0.0, 0.0);
	const double Low = (1.0 - Now.Alert) * (1.0 - Run);  // searching: nose to the ground, slowly from side to side
	const double Search = FMath::Sin(Seconds * 0.9) * Low;
	Out.Bend[3] = FVector(24.0 * Low - 9.0 * Now.Alert + 2.0 * Beat * Moving, 0.0, LookYaw * 0.35 * Now.Alert + 16.0 * Search);
	Out.Bend[4] = FVector(4.0 * Low + 2.0 * Breath - LookPitch * 0.3, 0.0, LookYaw * 0.4 * Now.Alert + 10.0 * Search);
	return Out;
}

void FRadiciPuppet::Hang(int32 Side, const FVector& Degrees, FVector& Elbow, FVector& Wrist) const
{
	const double Out = Side ? 1.0 : -1.0;
	const FVector Joints[] = {Rest[Id(Side ? ERadiciBone::UpperArmR : ERadiciBone::UpperArmL)], Rest[Id(Side ? ERadiciBone::ForearmR : ERadiciBone::ForearmL)], Rest[Id(Side ? ERadiciBone::HandR : ERadiciBone::HandL)]};
	const FQuat Turn = FQuat(FVector::YAxisVector, -FMath::DegreesToRadians(Degrees.X)) * FQuat(FVector::XAxisVector, FMath::DegreesToRadians(Degrees.Y * Out));
	const double Bend = FMath::DegreesToRadians(Degrees.Z);
	const FVector UpperWay = Turn.RotateVector(-FVector::ZAxisVector);
	const FVector ForeWay = (UpperWay * FMath::Cos(Bend) + Turn.RotateVector(FVector(1.0, -0.22 * Out, 0.0).GetSafeNormal()) * FMath::Sin(Bend)).GetSafeNormal();
	Elbow = UpperWay * FVector::Distance(Joints[0], Joints[1]);
	Wrist = Elbow + ForeWay * FVector::Distance(Joints[1], Joints[2]);
}

void FRadiciPuppet::Solve(const FStance& Stance)
{
	FQuat Turns[RadiciBoneCount];
	for (FQuat& Turn : Turns)
	{
		Turn = FQuat::Identity;
	}
	const auto Follow = [&](ERadiciBone Bone)
	{
		const int32 Parent = BoneParents[Id(Bone)];
		Places[Id(Bone)] = Places[Parent] + Turns[Parent].RotateVector(Rest[Id(Bone)] - Rest[Parent]);
		Turns[Id(Bone)] = Turns[Parent];
	};

	Places[Id(ERadiciBone::Root)] = Rest[Id(ERadiciBone::Root)];
	const ERadiciBone Back[] = {ERadiciBone::Pelvis, ERadiciBone::Spine, ERadiciBone::Chest, ERadiciBone::Neck, ERadiciBone::Head};
	for (int32 Index = 0; Index < 5; ++Index)
	{
		Follow(Back[Index]);
		if (Index == 0)
		{
			Places[Id(ERadiciBone::Pelvis)] += Stance.Pelvis;
		}
		Turns[Id(Back[Index])] = Turns[Id(Back[Index])] * Bent(Stance.Bend[Index]);
	}

	for (int32 Side = 0; Side < 2; ++Side)
	{
		const double Out = Side ? 1.0 : -1.0;
		const ERadiciBone Thigh = Side ? ERadiciBone::ThighR : ERadiciBone::ThighL, Shin = Side ? ERadiciBone::ShinR : ERadiciBone::ShinL, Foot = Side ? ERadiciBone::FootR : ERadiciBone::FootL;
		{
			Follow(Thigh);
			const FVector RestThigh = Rest[Id(Shin)] - Rest[Id(Thigh)], RestShin = Rest[Id(Foot)] - Rest[Id(Shin)];
			FVector Ankle = Stance.Ankle[Side];
			const FVector Straight = (Ankle - Places[Id(Thigh)]).GetSafeNormal();
			const double Spread = FMath::DegreesToRadians(Stance.KneesOut + Stance.Bend[0].Z * Out);
			const FVector Facing = bAnimal ? FVector::XAxisVector : (KneeSide(Straight) * FMath::Cos(Spread) + FVector(0.0, Out * FMath::Sin(Spread), 0.0)).GetSafeNormal();
			const FVector Knee = BendTo(Places[Id(Thigh)], Ankle, RestThigh.Size(), RestShin.Size(), Facing);
			const FVector RestFacing = FVector::XAxisVector;
			Turns[Id(Thigh)] = FrameOf(Knee - Places[Id(Thigh)], Facing) * FrameOf(RestThigh, RestFacing).Inverse();
			Turns[Id(Shin)] = FrameOf(Ankle - Knee, Facing) * FrameOf(RestShin, RestFacing).Inverse();
			Places[Id(Shin)] = Knee;
			Places[Id(Foot)] = Ankle;
			Turns[Id(Foot)] = FQuat(FVector::ZAxisVector, FMath::DegreesToRadians(Stance.Sole[Side].Z * Out)) * FQuat(FVector::YAxisVector, -FMath::DegreesToRadians(Stance.Sole[Side].X));
		}
		const ERadiciBone Upper = Side ? ERadiciBone::UpperArmR : ERadiciBone::UpperArmL, Fore = Side ? ERadiciBone::ForearmR : ERadiciBone::ForearmL, Hand = Side ? ERadiciBone::HandR : ERadiciBone::HandL;
		Follow(Upper);
		const FVector Shoulder = Places[Id(Upper)];
		const FVector RestUpper = Rest[Id(Fore)] - Rest[Id(Upper)], RestFore = Rest[Id(Hand)] - Rest[Id(Fore)];
		if (bAnimal)
		{
			FVector Paw = Stance.Hand[Side];
			const FVector Facing = -FVector::XAxisVector;
			const FVector Elbow = BendTo(Shoulder, Paw, RestUpper.Size(), RestFore.Size(), Facing);
			Turns[Id(Upper)] = FrameOf(Elbow - Shoulder, Facing) * FrameOf(RestUpper, Facing).Inverse();
			Turns[Id(Fore)] = FrameOf(Paw - Elbow, Facing) * FrameOf(RestFore, Facing).Inverse();
			Turns[Id(Hand)] = FQuat(FVector::YAxisVector, -FMath::DegreesToRadians(Stance.Arm[Side].X));
			Places[Id(Fore)] = Elbow;
			Places[Id(Hand)] = Paw;
			continue;
		}
		// Hanging and swinging first, as the chest carries it; then pulled towards the place to reach for.
		const FQuat Chest = Turns[Id(ERadiciBone::Chest)];
		FVector HangingElbow, HangingWrist;
		Hang(Side, Stance.Arm[Side], HangingElbow, HangingWrist);
		HangingElbow = Shoulder + Chest.RotateVector(HangingElbow);
		HangingWrist = Shoulder + Chest.RotateVector(HangingWrist);
		FVector Wrist = FMath::Lerp(HangingWrist, Stance.Hand[Side], Stance.Reach[Side]);
		const FVector Outwards = (HangingElbow - (Shoulder + HangingWrist) * 0.5).GetSafeNormal(1e-4, FVector(-1.0, 0.0, 0.0));
		const FVector ElbowSide = FMath::Lerp(Outwards, FVector(-0.45, 0.55 * Out, -0.70), Stance.Reach[Side]);
		const FVector ElbowAt = BendTo(Shoulder, Wrist, RestUpper.Size(), RestFore.Size(), ElbowSide);
		Turns[Id(Upper)] = FQuat::FindBetweenVectors(Chest.RotateVector(RestUpper), ElbowAt - Shoulder) * Chest;
		Turns[Id(Fore)] = FQuat::FindBetweenVectors(Turns[Id(Upper)].RotateVector(RestFore), Wrist - ElbowAt) * Turns[Id(Upper)];
		Turns[Id(Hand)] = Turns[Id(Fore)];
		if (!Action.Fingers.IsZero() && Now.Reach[Side] > 0.001f)
		{
			const auto Mirrored = [Out](const FVector& Way) { return FVector(Way.X, Way.Y * Out, Way.Z); };
			const FQuat Shown = FrameOf(Mirrored(Action.Fingers), Mirrored(Action.Palm)) * FrameOf(RestFore, FVector(0.0, -Out, 0.0)).Inverse();
			Turns[Id(Hand)] = FQuat::Slerp(Turns[Id(Fore)], Shown, Now.Reach[Side]);
			// A hand turns over along the whole forearm, not only at the wrist.
			FQuat Swing, Twist;
			(Turns[Id(Hand)] * Turns[Id(Fore)].Inverse()).ToSwingTwist((Wrist - ElbowAt).GetSafeNormal(), Swing, Twist);
			Turns[Id(Fore)] = FQuat::Slerp(FQuat::Identity, Twist, 0.5) * Turns[Id(Fore)];
		}
		Places[Id(Fore)] = ElbowAt;
		Places[Id(Hand)] = Wrist;
	}

	Follow(ERadiciBone::Jaw);
	Follow(ERadiciBone::Tail1);
	Follow(ERadiciBone::Tail2);
	if (bAnimal)
	{
		const double Pant = 7.0 + 5.0 * FMath::Sin(Seconds * 7.0);
		Turns[Id(ERadiciBone::Jaw)] = Turns[Id(ERadiciBone::Head)] * Bent(FVector(Pant * (0.35 + 0.65 * Soft(200.0, 500.0, Now.Speed)), 0.0, 0.0));
		// Down and loose while searching, up when it has seen something. The tail points back: forward bends lift it.
		const double Up = 62.0 * Now.Alert, Wag = 9.0 * FMath::Sin(Seconds * 2.3);
		Turns[Id(ERadiciBone::Tail1)] = Turns[Id(ERadiciBone::Pelvis)] * Bent(FVector(Up, 0.0, Wag));
		Places[Id(ERadiciBone::Tail2)] = Places[Id(ERadiciBone::Tail1)] + Turns[Id(ERadiciBone::Tail1)].RotateVector(Rest[Id(ERadiciBone::Tail2)] - Rest[Id(ERadiciBone::Tail1)]);
		Turns[Id(ERadiciBone::Tail2)] = Turns[Id(ERadiciBone::Tail1)] * Bent(FVector(Up * 0.5, 0.0, Wag * 1.4));
	}
	for (int32 Bone = 0; Bone < RadiciBoneCount; ++Bone)
	{
		Moves[Bone] = FTransform(Turns[Bone], Places[Bone] - Turns[Bone].RotateVector(Rest[Bone]));
	}
}
