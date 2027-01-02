#pragma once

#include "CoreMinimal.h"

/** The joints of people and animals. The models use the same names in lower case: upperarm_l, thigh_r... */
enum class ERadiciBone : uint8
{
	Root, Pelvis, Spine, Chest, Neck, Head,
	UpperArmL, ForearmL, HandL, ThighL, ShinL, FootL,
	UpperArmR, ForearmR, HandR, ThighR, ShinR, FootR,
	Jaw, Tail1, Tail2,
	Count
};

constexpr int32 RadiciBoneCount = static_cast<int32>(ERadiciBone::Count);

const TCHAR* RadiciBoneName(int32 Bone);
int32 RadiciBoneParent(int32 Bone);

/** What a figure should be doing. From 0 to 1 unless a line says otherwise; the puppet changes softly. */
struct FRadiciAction
{
	float Speed = 0.0f;   // cm/s over the ground
	float Crouch = 0.0f;
	float Work = 0.0f;    // down on the heels, hands busy on the ground in front
	float Build = 0.0f;   // standing, hands busy at the height of the chest
	float Dig = 0.0f;     // down on the knees, both hands on a stick
	float Sit = 0.0f;     // on the ground with the knees up
	float Cold = 0.0f;    // arms folded, shivering
	float Limp = 0.0f;
	float Alert = 0.0f;   // an animal that has seen something
	float Lie = 0.0f;     // on the back, head towards -X
	float Rise = 0.0f;    // with Lie at 1: the way from lying to standing

	FVector Hand[2] = {FVector::ZeroVector, FVector::ZeroVector};  // left, right: a place to reach for, in the figure's space
	float Reach[2] = {0.0f, 0.0f};
	FVector Fingers = FVector::ZeroVector, Palm = FVector::ZeroVector;  // with Reach: where the right hand points and where its palm looks; the left hand mirrors it
	FVector Look = FVector::ZeroVector;  // a place to look at, in the figure's space
	bool bLook = false;
};

/**
 * Moves a skeleton without recorded animation: walking, running, crouching, working and sitting are worked
 * out from a few numbers and from the figure's own proportions, so the same movements fit a hunter, a child,
 * a hyena and whatever body the player makes. X is forward, Y right, Z up, in cm.
 */
class FRadiciPuppet
{
public:
	/** The joints of the model as it was made: standing, arms a little away from the body. */
	void SetRest(const FVector (&Joints)[RadiciBoneCount], double InHeight, bool bInAnimal);
	bool IsReady() const { return Height > 1.0; }

	FRadiciAction Action;
	double ArmsOut = 0.0;  // degrees: the arms hang at least so far from the body, beside wide clothes

	void Update(float DeltaSeconds);
	/** Skips the soft changes: for cuts and teleports. */
	void Snap();
	/** Goes on with the movement of another figure, whose place this one takes. */
	void Continue(const FRadiciPuppet& Other);

	/** Takes a point of the resting figure to where it is now. */
	const FTransform& Move(ERadiciBone Bone) const { return Moves[static_cast<int32>(Bone)]; }
	const FTransform& Move(int32 Bone) const { return Moves[Bone]; }
	FVector Joint(ERadiciBone Bone) const { return Places[static_cast<int32>(Bone)]; }
	FVector RestJoint(ERadiciBone Bone) const { return Rest[static_cast<int32>(Bone)]; }
	/** Where the elbow and the wrist of a hanging arm are, from its shoulder. Degrees: forward, away from the body, elbow. */
	void Hang(int32 Side, const FVector& Degrees, FVector& Elbow, FVector& Wrist) const;
	double GetHeight() const { return Height; }

	/** How many feet touched the ground in the last update. */
	int32 Footfalls() const { return Landed; }

private:
	struct FStance;

	void Ease(float DeltaSeconds);
	FStance Person() const;
	FStance Animal() const;
	FStance Gait(double Speed) const;
	FStance LyingToStanding(double Way) const;
	void Solve(const FStance& Stance);
	double StrideOf(double Speed) const;

	FVector Rest[RadiciBoneCount];
	FVector Places[RadiciBoneCount];
	FTransform Moves[RadiciBoneCount];
	double Height = 0.0;
	double Leg = 1.0;       // hip to ankle, stretched
	bool bAnimal = false;

	FRadiciAction Now;      // where the soft changes have got to
	double LookYaw = 0.0, LookPitch = 0.0;
	double Phase = 0.0;     // of the walk: 0 when the left foot lands, pi when the right one does
	double Seconds = 0.0;
	int32 Landed = 0;
};
