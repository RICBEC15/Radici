#pragma once

#include "CoreMinimal.h"
#include "ProceduralMeshComponent.h"

#include "RadiciPuppet.h"

#include "radici/character/hair.hpp"

#include <atomic>

/** Lets the character core spread its work over Unreal's worker threads. */
radici::character::ParallelFor RadiciMakeParallelFor();

/** How finely a character is made. */
struct FRadiciDetail
{
	float Body = 0.9f;   // cm between the points of the body
	float Face = 0.32f;  // the same on the face
	int32 Sparse = 2;    // one lock of hair in so many, each of them wider
	int32 Fur = 2;       // the same for the tufts of fur
};

/**
 * A character exactly as made in the character editor, dressed and able to move: the Immortal in a hide tunic and
 * a fur, Saelith in a dress and a cape of deer hide. The body, its painted skin and the hair come from the character
 * core; hands, feet and clothes are made here around whatever shape it has.
 */
class FRadiciCharacter
{
public:
	/** Makes everything. It touches nothing of the engine, so any thread can do it. False when GiveUp became true. */
	bool Make(const radici::character::ParamTable& Table, const radici::character::Preset& Preset, const FRadiciDetail& InDetail, const std::atomic<bool>* GiveUp = nullptr);
	/**
	 * Gives what was made to two components, where the puppet is, with its materials. Most of the points are on the head
	 * and only turn with it: they stay as they are in HeadMesh, which is attached to BodyMesh and moves as a whole.
	 */
	void Fill(UProceduralMeshComponent& BodyMesh, UProceduralMeshComponent& HeadMesh);
	/** Puts both where the puppet is. */
	void Show(UProceduralMeshComponent& BodyMesh, UProceduralMeshComponent& HeadMesh);
	/** All of it at once for the Immortal as the player saved him. False, with a line in the log, when the settings can't be read. */
	bool BuildSaved(UProceduralMeshComponent& BodyMesh, UProceduralMeshComponent& HeadMesh);

	/** The middle of a hand, in the body's own space. 0 = left, 1 = right. */
	FVector Palm(int32 Side) const;
	const radici::character::Layout& GetLayout() const { return Layout; }
	int32 CountTriangles() const;

	FRadiciPuppet Puppet;

private:
	static constexpr int32 Turns = 72;       // angles around the body
	static constexpr double RowSize = 1.5;   // cm of height
	static constexpr int32 CoverRows = 26;   // of the hide over the shoulders
	static constexpr int32 LegTurns = 24;    // angles around a shin

	enum ESheet { Skin, Eyes, Hair, Hide, Fur, Bone, Leaf, SheetCount };

	/** Which joints carry a point, and how much. */
	struct FHold
	{
		uint8 Bone[4] = {0, 0, 0, 0};
		float Share[4] = {1.0f, 0.0f, 0.0f, 0.0f};

		static FHold On(ERadiciBone Bone);
	};
	/** Everything made of one material. */
	struct FSheet
	{
		TArray<FVector3f> Points, Normals, Along;
		TArray<FVector2f> UVs;
		TArray<FLinearColor> Paint;
		TArray<FHold> Holds;
		TArray<int32> Triangles;

		TArray<FVector> ShownPoints, ShownNormals;
		TArray<FProcMeshTangent> ShownAlong;

		int32 Add(const FVector& Point, const FVector& Normal, const FVector& InAlong, const FVector2D& UV, const FLinearColor& Color, const FHold& Hold);
		/** Room for more points, to be written with Set from any thread. Returns the first. */
		int32 Grow(int32 Count);
		/** The same for so many locks of hair or fur, to be written with Lock. Returns the first point of the first. */
		int32 GrowLocks(int32 Count);
		void Set(int32 Index, const FVector& Point, const FVector& Normal, const FVector& InAlong, const FVector2D& UV, const FLinearColor& Color, const FHold& Hold);
		/** The triangles that Wanted picks, with only the points they use. */
		FSheet Part(TFunctionRef<bool(const int32* Corners)> Wanted) const;
	};
	struct FLimb
	{
		ERadiciBone Bone;
		FVector From, To;
		double ThickFrom, ThickTo;
	};
	/** A surface made of rows and columns: how a point of it is found, and what it is like. */
	struct FWeave
	{
		int32 Rows = 2, Columns = 3;
		bool bRound = true;     // the last column meets the first
		bool bInside = false;   // also seen from within
		TFunction<FVector(int32 Row, int32 Column)> Point;
		TFunction<FLinearColor(const FVector& Point, int32 Row, int32 Column)> Paint;
		TFunction<FHold(const FVector& Point)> Hold;
		double Tile = 60.0;     // cm of one repeat of the texture
	};
	/** How a belted garment is cut. */
	struct FCut
	{
		int32 Rows = 58;
		double Ragged = 1.0;   // how uneven the edge is
		double Flare = 0.13;   // how much wider it gets for each cm below the hips
		double Folds = 1.0;
		double Blouse = 1.7;   // cm of it pulled out over the belt
		double Worn = 0.70;    // how dark the edge and the waist got
		FLinearColor Color, Pale, Dark;
	};

	// RadiciCharacter.cpp: the body and the hair.
	void SetJoints();
	/** Arm: 0 = a point that belongs to no arm, 1 = the left one, 2 = the right one. */
	FHold HoldOf(const FVector& Point, int32 Arm = 0) const;
	/** The middle of a shin at a height. */
	FVector ShinAt(int32 Side, double Z) const;
	TArray<uint8> FindArms(const radici::character::MeshSection& Section) const;
	void AddBody(const radici::character::BodyMesh& Built);
	void Comb(const radici::character::Hair& Grown);
	/** A sprig of leaves over one ear. */
	void Adorn(const radici::character::Hair& Grown);
	void Pack();
	void Pose();
	void Weave(FSheet& Sheet, const FWeave& How) const;
	/** A cord along a line of points. */
	void Cord(FSheet& Sheet, const TArray<FVector>& Line, double Thick, bool bRound, TFunctionRef<FLinearColor(int32 Step)> Paint, TFunction<FHold(const FVector&)> Hold) const;
	void Bead(FSheet& Sheet, const FVector& Middle, const FVector& Way, double Long, double Thick, const FLinearColor& Color, const FHold& Hold) const;
	static constexpr int32 LockPoints = 5;
	/** One of the locks that GrowLocks made room for. First: its first point. */
	void Lock(FSheet& Sheet, int32 First, const FVector& Root, const FVector& Way, const FVector& Out, double Long, double Wide, const FLinearColor& Dark, const FLinearColor& Light, const FHold& Hold) const;

	// RadiciCharacterHands.cpp: what the core leaves rough.
	void ShapeHands();
	void ShapeFeet();

	// RadiciCharacterClothes.cpp
	FHold TunicHold(const FVector& Point) const;
	FHold MantleHold(const FVector& Point) const;
	/** The hide around a leg at a height: how thick it is, how it slopes and its color. False above the wraps. */
	bool Wrapped(const FVector& Point, double& Thick, double& Slope, FLinearColor& Color) const;
	void Measure();
	double Look(const TArray<double>& Reach, double Z, int32 Turn) const;
	FVector Around(double Reach, double Turn, double Z) const;
	FVector CoverAt(double Row, double Turn) const;
	/** A belted garment. Returns its lower edge. */
	TArray<FVector> CutTunic(const FCut& Cut);
	/** How far out the arms have to hang beside something that reaches so far from the axis. */
	void ClearArms(TFunctionRef<double(const FVector& Point)> Reach);
	void Fringe(const TArray<FVector>& Edge, int32 Strips, double Short, double Long, double Wide, const FLinearColor& Dark, const FLinearColor& Light, bool bOnCover);
	/** Lays a hide over the shoulders, from the neck down to Lower. */
	void Drape(const double (&Lower)[Turns], double AtNeck, double AtEdge, double Folds);
	/** Fur on it, between two parts of its way down: 0 = at the neck, 1 = its edge. */
	void Tuft(int32 Count, double From, double To, double Short, double Long, const FLinearColor& Dark, const FLinearColor& Light);
	/** Moves a point out of the hide that lies on the shoulders, if it is in it. */
	FVector OverClothes(const FVector& Point) const;
	void SewHides();
	void SewDress();
	void SewShoes();

	TArray<FSheet> Sheets;      // what bends
	TArray<FSheet> HeadSheets;  // what only goes with the head
	TArray<FLimb> Limbs;
	radici::character::Layout Layout;
	FRadiciDetail Detail;
	bool bElf = false;
	double Grime = 1.0;
	double Tall = 170.0;
	double Hem = 0.0, Belt = 0.0, Collar = 0.0, WrapTop = 0.0;  // heights
	double FootLong = 0.0;
	FVector Fingertips[2];
	FLinearColor SkinColor;
	TArray<double> Reaches;   // how far the body reaches from its axis, by height and by angle
	TArray<double> Draped;    // the same with the arms, and never narrower than what is above
	TArray<double> Calves;    // how far the left shin, then the right one, reaches from its own axis
	double Wrists[2] = {0.0, 0.0};        // how thick the arms are where the hands begin
	TArray<FVector> Cover;                // the hide over the shoulders, row by row from the neck down
	double CoverThick[CoverRows] = {};    // and how far the hair keeps from it
};
