#pragma once

#include "CoreMinimal.h"

#include "radici/sim/missions.hpp"

/** What is underfoot: how steps sound, and where grass grows. */
enum class ERadiciGround : uint8 { Grass, Earth, Mud, Water };

/** A piece of ground ready to draw. */
struct FRadiciGroundPiece
{
	TArray<FVector> Points;
	TArray<FVector> Normals;
	TArray<FLinearColor> Paint;  // red = mud, green = bare earth, blue = how dry the grass is
	TArray<int32> Triangles;
};

/**
 * The shape of the land of one mission, worked out from what its script places: a gently rolling plain, a
 * hill, a stream or a pool where there is water, flat ground under tracks and stones. It is only for the
 * eyes: the rules are flat. Everything in cm.
 */
class FRadiciLand
{
public:
	static constexpr double WaterLevel = -12.0;

	void Plan(const radici::sim::MissionRun& Run);

	double HeightAt(double X, double Y) const;
	/** Where feet stand: the ground, or the stone lying on it. */
	double FootingAt(double X, double Y) const;
	ERadiciGround GroundAt(double X, double Y) const;
	FLinearColor PaintAt(double X, double Y) const;
	/** 0 = nothing grows here, 1 = thick grass. */
	double GrassAt(double X, double Y) const;
	/** How far the nearest bank is; negative in the water. */
	double WaterAway(double X, double Y) const;

	/** The land cut into pieces: fine where there are banks and puddles, coarse towards the horizon. */
	TArray<FRadiciGroundPiece> Cut() const;
	double GetHalfSize() const { return HalfSize; }
	/** Is there a stream, a pool or a marsh? */
	bool IsWet() const { return bStream || bMarsh || !Pools.IsEmpty(); }

private:
	struct FSpot
	{
		FVector2D At = FVector2D::ZeroVector;
		double Radius = 0.0, Edge = 200.0;   // as given inside the radius, fading out over the edge
		double Level = 0.0, Rough = 0.0;     // its height, and how uneven it is
		double Mud = 0.0, Bare = 0.0;
	};
	struct FHill
	{
		FVector2D At;
		double Radius, Height;
	};
	struct FPool
	{
		FVector2D At;
		double Radius;
		TArray<FVector2D> Bars;  // of gravel, just out of the water
	};

	double Plain(double X, double Y) const;
	double StreamAway(double X, double Y) const;
	double PoolAway(const FPool& Pool, double X, double Y) const;
	bool NeedsDetail(const FBox2D& Area) const;

	double HalfSize = 20000.0;
	FVector2D Shift = FVector2D::ZeroVector;
	TArray<FSpot> Spots;
	TArray<FHill> Hills;
	TArray<FPool> Pools;
	TArray<FVector2D> Ledges;   // rock with a bank of earth behind it, open to the north (+X)
	TArray<FVector2D> Slabs;    // flat stones
	bool bStream = false, bMarsh = false;
	FVector2D Stream = FVector2D::ZeroVector;
};
