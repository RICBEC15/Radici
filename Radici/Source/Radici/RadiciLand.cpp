#include "RadiciLand.h"

#include "Algo/StableSort.h"
#include "Async/ParallelFor.h"

using namespace radici::sim;

namespace
{
	// 0 to 1, smooth, one swell for each unit of Place.
	double Swell(const FVector2D& Place)
	{
		return 0.5 + 0.5 * FMath::PerlinNoise2D(Place);
	}

	double Within(double Distance, double Radius, double Edge)
	{
		return 1.0 - FMath::SmoothStep(Radius, Radius + Edge, Distance);
	}

	constexpr double TileSize = 6000.0;
	constexpr int32 FineCells = 75, PlainCells = 24;
}

void FRadiciLand::Plan(const MissionRun& Run)
{
	*this = FRadiciLand();
	const MissionDef& Def = Run.def();
	HalfSize = Def.halfSize;
	FRandomStream Random(static_cast<int32>(contentId(Def.id)));
	Shift = FVector2D(Random.FRandRange(-4.0e5, 4.0e5), Random.FRandRange(-4.0e5, 4.0e5));

	// The hills come first: everything else lies on them.
	for (const MissionEntity& Entity : Run.entities())
	{
		if (Def.entities[Entity.def].kind == "hill")
		{
			Hills.Add({FVector2D(Entity.at.x, Entity.at.y), 4600.0, 720.0});
		}
	}
	for (const MissionEntity& Entity : Run.entities())
	{
		const MissionEntityDef& Thing = Def.entities[Entity.def];
		const std::string& Kind = Thing.kind;
		const FVector2D At(Entity.at.x, Entity.at.y);
		const double Radius = Thing.radius;
		const double Level = Plain(At.X, At.Y);
		if (Kind == "water")
		{
			bStream = true;
			Stream = At;
		}
		else if (Kind == "mussel")
		{
			if (Pools.IsEmpty())
			{
				Pools.Add({FVector2D(Thing.points[0].x, Thing.points[0].y), Thing.spread * 1.22, {}});
			}
			Pools[0].Bars.Add(At);
		}
		else if (Kind == "hollow_dry")
		{
			Ledges.Add(At);
			Spots.Add({At + FVector2D(-120.0, 0.0), 560.0, 420.0, Level, 0.0, 0.0, 1.0});
		}
		else if (Kind == "stone")
		{
			Spots.Add({At, 190.0, 260.0, Level, 0.0, 0.0, 0.8});
		}
		else if (Kind == "flat_stone")
		{
			Slabs.Add(At);
			Spots.Add({At, 260.0, 300.0, Level, 0.0, 0.0, 0.85});
		}
		else if (Kind == "mud" || Kind == "fork")
		{
			Spots.Add({At, Radius + 60.0, 320.0, Level, 0.0, 1.0, 0.0});
		}
		else if (Kind == "hollow_wet")
		{
			bMarsh = true;
			Spots.Add({At, Radius * 0.8, 420.0, -9.0, 9.0, 1.0, 0.0});
		}
		else if (Kind == "trampled_grass")
		{
			Spots.Add({At, 180.0, 220.0, Level, 0.0, 0.0, 0.35});
		}
		else if (Kind == "sign" || Kind == "print_small" || Kind == "sign_child")
		{
			Spots.Add({At, 130.0, 150.0, Level, 0.0, 0.85, 0.0});
		}
		else if (Kind == "camp")
		{
			Spots.Add({At, 950.0, 420.0, Level, 0.0, 0.0, 0.9});
		}
		else if (Kind == "reeds" || Kind == "reeds_edge")
		{
			bMarsh = true;
			Spots.Add({At, Radius * 0.85, 650.0, -6.0, 15.0, 0.75, 0.0});
		}
	}
	// A track pressed in a marsh keeps its own dry place: what was added last wins, so those go last.
	Algo::StableSortBy(Spots, [](const FSpot& Spot) { return -Spot.Radius; });
}

double FRadiciLand::Plain(double X, double Y) const
{
	const FVector2D Place = FVector2D(X, Y) + Shift;
	double Height = 6.0 + 62.0 * Swell(Place / 11000.0) + 26.0 * Swell(Place / 4300.0) + 10.0 * Swell(Place / 1300.0);
	for (const FHill& Hill : Hills)
	{
		const double Part = 1.0 - FVector2D::DistSquared(Hill.At, FVector2D(X, Y)) / FMath::Square(Hill.Radius);
		if (Part > 0.0)
		{
			Height += Hill.Height * FMath::Square(Part) * (0.92 + 0.16 * Swell(Place / 900.0));
		}
	}
	// Beyond the mission the land rises and falls for real.
	const double Beyond = FMath::Max(FMath::Abs(X), FMath::Abs(Y)) - HalfSize;
	if (Beyond > 0.0)
	{
		Height += FMath::SmoothStep(0.0, 90000.0, Beyond) * (1900.0 * Swell(Place / 62000.0) + 500.0 * Swell(Place / 23000.0));
	}
	return Height;
}

// The stream comes from the west and winds its way east.
double FRadiciLand::StreamAway(double X, double Y) const
{
	const double Along = X - Stream.X;
	const double Middle = Stream.Y + 0.176 * Along + 1200.0 * FMath::Sin(Along / 5500.0) + 260.0 * FMath::Sin(Along / 1300.0);
	const double Slope = 0.176 + 1200.0 / 5500.0 * FMath::Cos(Along / 5500.0) + 0.2 * FMath::Cos(Along / 1300.0);
	return FMath::Abs(Y - Middle) / FMath::Sqrt(1.0 + Slope * Slope);
}

double FRadiciLand::PoolAway(const FPool& Pool, double X, double Y) const
{
	const FVector2D Out = FVector2D(X, Y) - Pool.At;
	const double Angle = FMath::Atan2(Out.Y, Out.X);
	return Out.Size() - Pool.Radius * (1.0 + 0.11 * FMath::Sin(3.0 * Angle + 1.0) + 0.06 * FMath::Sin(5.0 * Angle + 2.0));
}

double FRadiciLand::WaterAway(double X, double Y) const
{
	double Away = bStream ? StreamAway(X, Y) - 240.0 : 1.0e6;
	for (const FPool& Pool : Pools)
	{
		Away = FMath::Min(Away, PoolAway(Pool, X, Y));
	}
	return Away;
}

double FRadiciLand::HeightAt(double X, double Y) const
{
	const FVector2D Place(X, Y);
	double Height = Plain(X, Y);
	for (const FVector2D& Ledge : Ledges)
	{
		const double Behind = Ledge.X - X, Aside = FMath::Abs(Y - Ledge.Y);
		if (Behind > 350.0 && Behind < 4200.0 && Aside < 1900.0)
		{
			Height += 250.0 * FMath::SmoothStep(420.0, 1000.0, Behind) * (1.0 - FMath::SmoothStep(1500.0, 4200.0, Behind)) * (1.0 - FMath::SmoothStep(450.0, 1900.0, Aside));
		}
	}
	for (const FSpot& Spot : Spots)
	{
		const double Distance = FVector2D::Distance(Place, Spot.At);
		if (Distance < Spot.Radius + Spot.Edge)
		{
			const double Level = Spot.Rough > 0.0 ? Spot.Level + Spot.Rough * FMath::PerlinNoise2D((Place + Shift) / 270.0) + Spot.Rough * 0.4 * FMath::PerlinNoise2D((Place + Shift) / 95.0) : Spot.Level;
			Height = FMath::Lerp(Height, Level, Within(Distance, Spot.Radius, Spot.Edge));
		}
	}
	if (bStream)
	{
		const double Away = StreamAway(X, Y);
		if (Away < 2400.0)
		{
			Height = FMath::Lerp(FMath::Min(Height, 26.0), Height, FMath::SmoothStep(600.0, 2400.0, Away));
			Height = FMath::Lerp(-54.0 + 12.0 * Swell((Place + Shift) / 420.0), Height, FMath::SmoothStep(60.0, 400.0, Away));
		}
	}
	for (const FPool& Pool : Pools)
	{
		const double Away = PoolAway(Pool, X, Y);
		if (Away < 1600.0)
		{
			Height = FMath::Lerp(FMath::Min(Height, 24.0), Height, FMath::SmoothStep(200.0, 1600.0, Away));
			Height = FMath::Lerp(-36.0 + 10.0 * Swell((Place + Shift) / 300.0), Height, FMath::SmoothStep(-330.0, 260.0, Away));
			for (const FVector2D& Bar : Pool.Bars)
			{
				const double Near = Within(FVector2D::Distance(Place, Bar), 70.0, 190.0);
				Height = FMath::Max(Height, FMath::Lerp(Height, -7.0, Near));
			}
		}
	}
	return Height;
}

double FRadiciLand::FootingAt(double X, double Y) const
{
	double Height = HeightAt(X, Y);
	for (const FVector2D& Slab : Slabs)
	{
		const double Out = FVector2D((X - Slab.X) / 195.0, (Y - Slab.Y) / 155.0).Size();
		if (Out < 1.05)
		{
			Height += 47.0 * (1.0 - FMath::SmoothStep(0.90, 1.05, Out));
		}
	}
	return Height;
}

FLinearColor FRadiciLand::PaintAt(double X, double Y) const
{
	const FVector2D Place(X, Y);
	double Mud = 0.0, Bare = 0.0;
	for (const FSpot& Spot : Spots)
	{
		const double Distance = FVector2D::Distance(Place, Spot.At);
		if (Distance < Spot.Radius + Spot.Edge)
		{
			const double Here = Within(Distance, Spot.Radius * 0.9, Spot.Edge * 0.8);
			Mud = FMath::Max(Mud, Spot.Mud * Here);
			Bare = FMath::Max(Bare, Spot.Bare * Here);
		}
	}
	const double Away = WaterAway(X, Y);
	Mud = FMath::Max(Mud, 1.0 - FMath::SmoothStep(60.0, 300.0, Away));
	const double Dry = (0.25 + 0.75 * Swell((Place + Shift) / 8700.0)) * FMath::SmoothStep(200.0, 3600.0, Away);
	return FLinearColor(static_cast<float>(Mud), static_cast<float>(Bare), static_cast<float>(Dry));
}

ERadiciGround FRadiciLand::GroundAt(double X, double Y) const
{
	if (HeightAt(X, Y) < WaterLevel + 1.5)  // the shore is drawn a little above the water
	{
		return ERadiciGround::Water;
	}
	const FLinearColor Paint = PaintAt(X, Y);
	return Paint.R > 0.5f ? ERadiciGround::Mud : Paint.G > 0.5f || FootingAt(X, Y) > HeightAt(X, Y) + 10.0 ? ERadiciGround::Earth : ERadiciGround::Grass;
}

double FRadiciLand::GrassAt(double X, double Y) const
{
	const FLinearColor Paint = PaintAt(X, Y);
	const double Cover = FMath::Clamp(1.25 - 1.7 * FMath::Max(Paint.R, Paint.G), 0.0, 1.0);
	return Cover > 0.0 && HeightAt(X, Y) < WaterLevel + 2.0 ? 0.0 : Cover;
}

bool FRadiciLand::NeedsDetail(const FBox2D& Area) const
{
	for (const FSpot& Spot : Spots)
	{
		if (FMath::Sqrt(Area.ComputeSquaredDistanceToPoint(Spot.At)) < Spot.Radius + Spot.Edge)
		{
			return true;
		}
	}
	for (const FVector2D& Ledge : Ledges)
	{
		if (FMath::Sqrt(Area.ComputeSquaredDistanceToPoint(Ledge)) < 1500.0)
		{
			return true;
		}
	}
	for (const FPool& Pool : Pools)
	{
		if (FMath::Sqrt(Area.ComputeSquaredDistanceToPoint(Pool.At)) < Pool.Radius * 1.3 + 300.0)
		{
			return true;
		}
	}
	for (double X = Area.Min.X; bStream && X <= Area.Max.X; X += 300.0)
	{
		for (double Y = Area.Min.Y; Y <= Area.Max.Y; Y += 300.0)
		{
			if (StreamAway(X, Y) < 650.0)
			{
				return true;
			}
		}
	}
	return false;
}

TArray<FRadiciGroundPiece> FRadiciLand::Cut() const
{
	const int32 Side = FMath::CeilToInt32((HalfSize + 5000.0) * 2.0 / TileSize);
	const double Edge = Side * TileSize * 0.5;
	TArray<bool> Fine;
	Fine.SetNumZeroed(Side * Side);
	ParallelFor(Side * Side, [&](int32 Index)
	{
		const FVector2D Corner((Index % Side) * TileSize - Edge, (Index / Side) * TileSize - Edge);
		Fine[Index] = NeedsDetail(FBox2D(Corner, Corner + FVector2D(TileSize, TileSize)));
	});

	TArray<FRadiciGroundPiece> Pieces;
	Pieces.SetNum(Side * Side + 1);
	ParallelFor(Side * Side, [&](int32 Index)
	{
		const int32 Column = Index % Side, Row = Index / Side;
		const int32 Cells = Fine[Index] ? FineCells : PlainCells;
		const double Step = TileSize / Cells;
		const FVector2D Corner(Column * TileSize - Edge, Row * TileSize - Edge);
		const int32 Wide = Cells + 3;  // one more on each side, for the slopes at the edges
		TArray<double> Heights;
		Heights.SetNumUninitialized(Wide * Wide);
		for (int32 J = 0; J < Wide; ++J)
		{
			for (int32 I = 0; I < Wide; ++I)
			{
				Heights[J * Wide + I] = HeightAt(Corner.X + (I - 1) * Step, Corner.Y + (J - 1) * Step);
			}
		}
		// Next to a coarse piece, a fine one follows its straight edge: no gaps.
		const auto IsCoarse = [&](int32 C, int32 R) { return C >= 0 && R >= 0 && C < Side && R < Side && !Fine[R * Side + C]; };
		const auto Straight = [&](double X, double Y, bool bAlongX)
		{
			const double Long = TileSize / PlainCells;
			const double From = bAlongX ? Corner.X : Corner.Y, At = bAlongX ? X : Y;
			const double Node = From + FMath::Min(FMath::FloorToDouble((At - From) / Long + 1e-6), PlainCells - 1.0) * Long;
			const double A = bAlongX ? HeightAt(Node, Y) : HeightAt(X, Node), B = bAlongX ? HeightAt(Node + Long, Y) : HeightAt(X, Node + Long);
			return FMath::Lerp(A, B, (At - Node) / Long);
		};
		FRadiciGroundPiece& Piece = Pieces[Index];
		const int32 Count = Cells + 1;
		Piece.Points.Reserve(Count * Count);
		Piece.Normals.Reserve(Count * Count);
		Piece.Paint.Reserve(Count * Count);
		Piece.Triangles.Reserve(Cells * Cells * 6);
		for (int32 J = 0; J < Count; ++J)
		{
			for (int32 I = 0; I < Count; ++I)
			{
				const double X = Corner.X + I * Step, Y = Corner.Y + J * Step;
				double Z = Heights[(J + 1) * Wide + I + 1];
				if (Fine[Index])
				{
					if ((J == 0 && IsCoarse(Column, Row - 1)) || (J == Cells && IsCoarse(Column, Row + 1)))
					{
						Z = Straight(X, Y, true);
					}
					else if ((I == 0 && IsCoarse(Column - 1, Row)) || (I == Cells && IsCoarse(Column + 1, Row)))
					{
						Z = Straight(X, Y, false);
					}
				}
				Piece.Points.Add(FVector(X, Y, Z));
				Piece.Normals.Add(FVector(Heights[(J + 1) * Wide + I] - Heights[(J + 1) * Wide + I + 2], Heights[J * Wide + I + 1] - Heights[(J + 2) * Wide + I + 1], 2.0 * Step).GetSafeNormal());
				Piece.Paint.Add(PaintAt(X, Y));
				if (I < Cells && J < Cells)
				{
					const int32 A = J * Count + I;
					Piece.Triangles.Append({A, A + Count, A + 1, A + 1, A + Count, A + Count + 1});
				}
			}
		}
	});

	// Everything beyond, all the way to the far hills.
	TArray<double> Lines;
	for (const double Out : {420000.0, 300000.0, 220000.0, 160000.0, 115000.0, 80000.0, 54000.0, 36000.0, 23000.0, 14000.0, 8000.0, 4000.0, 1500.0})
	{
		Lines.Add(-Edge - Out);
	}
	for (double At = -Edge; At < Edge + 1.0; At += 1500.0)
	{
		Lines.Add(At);
	}
	const int32 Inside = Lines.Num();
	for (int32 Index = 12; Index >= 0; --Index)
	{
		Lines.Add(-Lines[Index]);
	}
	FRadiciGroundPiece& Far = Pieces.Last();
	const int32 Count = Lines.Num();
	const auto IsInside = [&](int32 I, int32 J) { return I > 13 && J > 13 && I < Inside - 1 && J < Inside - 1; };
	for (int32 J = 0; J < Count; ++J)
	{
		for (int32 I = 0; I < Count; ++I)
		{
			const double X = Lines[I], Y = Lines[J];
			const double Reach = FMath::Max(1500.0, 0.05 * FMath::Max(FMath::Abs(X), FMath::Abs(Y)));
			// Its inner border dips under the fine ground.
			Far.Points.Add(FVector(X, Y, HeightAt(X, Y) - (IsInside(I, J) ? 120.0 : 0.0)));
			Far.Normals.Add(FVector(HeightAt(X - Reach, Y) - HeightAt(X + Reach, Y), HeightAt(X, Y - Reach) - HeightAt(X, Y + Reach), 2.0 * Reach).GetSafeNormal());
			Far.Paint.Add(FLinearColor(0.0f, 0.0f, PaintAt(X, Y).B));
			if (I + 1 < Count && J + 1 < Count && !(I > 13 && J > 13 && I + 1 < Inside - 1 && J + 1 < Inside - 1))
			{
				const int32 A = J * Count + I;
				Far.Triangles.Append({A, A + Count, A + 1, A + 1, A + Count, A + Count + 1});
			}
		}
	}
	return Pieces;
}
