#pragma once

#include "CoreMinimal.h"
#include "ProceduralMeshComponent.h"

#include "RadiciPuppet.h"

/**
 * The Immortal exactly as made in the character editor, dressed in hides and able to move. The body comes
 * from the character core; the tunic, the fur and the hair are cut here around whatever shape it has.
 */
class FRadiciImmortal
{
public:
	/** Makes the body and the clothes. False, with a line in the log, when the settings can't be read. */
	bool Build(UProceduralMeshComponent& Target);
	/** Puts the mesh where the puppet is. */
	void Show(UProceduralMeshComponent& Target);
	/** The middle of a hand, in the body's own space. 0 = left, 1 = right. */
	FVector Palm(int32 Side) const;

	FRadiciPuppet Puppet;

private:
	/** Which joints carry a point, and how much. */
	struct FHold
	{
		uint8 Bone[4] = {0, 0, 0, 0};
		float Share[4] = {1.0f, 0.0f, 0.0f, 0.0f};
	};
	/** Everything made of one material. */
	struct FSheet
	{
		FString Material;
		TArray<FVector3f> Points, Normals, Along;
		TArray<FVector2D> UVs;
		TArray<FLinearColor> Paint;
		TArray<FHold> Holds;
		TArray<int32> Triangles;

		TArray<FVector> ShownPoints, ShownNormals;
		TArray<FProcMeshTangent> ShownAlong;

		int32 Add(const FVector& Point, const FVector& Normal, const FVector& Along, const FVector2D& UV, const FLinearColor& Color, const FHold& Hold);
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

	/** Arm: 0 = a point that belongs to no arm, 1 = the left one, 2 = the right one. */
	FHold HoldOf(const FVector& Point, int32 Arm = 0) const;
	FHold TunicHold(const FVector& Point) const;
	FHold MantleHold(const FVector& Point) const;
	void Weave(FSheet& Sheet, const FWeave& How) const;
	void ShapeHands(const FLinearColor& Color);
	void ShapeFeet(const FLinearColor& Color);
	void Lock(FSheet& Sheet, const FVector& Root, const FVector& Way, const FVector& Out, double Long, double Wide, const FLinearColor& Dark, const FLinearColor& Light, const FHold& Hold) const;
	void Sew(FRandomStream& Random);
	void Comb(const TArray<FVector>& Scalp, const TArray<FVector>& Outwards, const FLinearColor& Color, const FVector& Eye, const FBox& Mouth, FRandomStream& Random);

	TArray<FSheet> Sheets;
	TArray<FLimb> Limbs;
	double Tall = 170.0;
	double Hem = 0.0, Belt = 0.0, Collar = 0.0;  // heights
	double FootLong = 0.0;
	FVector Fingertips[2];
	TArray<double> Around;    // how far the body reaches from its axis, by height and by angle
	TArray<double> Draped;    // the same with the arms, and never narrower than what is above
};
