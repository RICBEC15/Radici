#pragma once

#include "CoreMinimal.h"

/** Colors and soft shapes that the skin, the hair and the clothes of a character share. */
namespace RadiciPaint
{
	inline const FLinearColor Dirt(0.27f, 0.21f, 0.155f);

	/** Paint is stored as the eye sees it, not as light adds up. */
	inline FLinearColor Coded(const FLinearColor& Light)
	{
		return FLinearColor(FMath::Pow(FMath::Max(Light.R, 0.0f), 1.0f / 2.2f), FMath::Pow(FMath::Max(Light.G, 0.0f), 1.0f / 2.2f), FMath::Pow(FMath::Max(Light.B, 0.0f), 1.0f / 2.2f));
	}

	inline FLinearColor Mixed(const FLinearColor& A, const FLinearColor& B, double T)
	{
		return FMath::Lerp(A, B, static_cast<float>(FMath::Clamp(T, 0.0, 1.0)));
	}

	inline FLinearColor Shaded(const FLinearColor& Color, double By)
	{
		const float Amount = static_cast<float>(By);
		return FLinearColor(Color.R * Amount, Color.G * Amount, Color.B * Amount);
	}

	inline double Cloudy(const FVector& Point, double Size)
	{
		return FMath::PerlinNoise3D(Point / Size);
	}

	/** From 0 at From to 1 at To, whichever of the two is larger. */
	inline double Soft(double From, double To, double X)
	{
		return From < To ? FMath::SmoothStep(From, To, X) : 1.0 - FMath::SmoothStep(To, From, X);
	}

	/** Skin that lives outdoors. Grime: 0 = just out of the water, 1 = a long time ago. */
	inline FLinearColor Weathered(const FLinearColor& Color, const FVector& Point, double Dusty, double Grime)
	{
		const double Dust = FMath::Max(Dusty * (0.55 + 0.9 * Cloudy(Point, 3.5)), 0.12 + 0.35 * Cloudy(Point, 13.0));
		return Mixed(Shaded(Color, FMath::Lerp(1.0, 0.92 + 0.20 * Cloudy(Point, 9.0), Grime)), Dirt, Grime * Dust);
	}
}
