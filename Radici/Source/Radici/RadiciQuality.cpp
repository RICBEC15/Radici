#include "RadiciQuality.h"

#include "Radici.h"

#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "HAL/IConsoleManager.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "RHIGlobals.h"
#include "ShaderCompiler.h"

void FRadiciQuality::Start()
{
	FParse::Value(FCommandLine::Get(), TEXT("RadiciQuality="), Fixed);
}

void FRadiciQuality::Stop()
{
	for (const TPair<FString, float>& Each : Before)
	{
		if (IConsoleVariable* Variable = IConsoleManager::Get().FindConsoleVariable(*Each.Key))
		{
			Variable->Set(Each.Value, ECVF_SetByCode);
		}
	}
	Before.Reset();
}

void FRadiciQuality::Set(const TCHAR* Name, float Value)
{
	if (IConsoleVariable* Variable = IConsoleManager::Get().FindConsoleVariable(Name))
	{
		Before.FindOrAdd(Name, Variable->GetFloat());
		Variable->Set(Value, ECVF_SetByCode);
	}
}

void FRadiciQuality::Excuse(float Longer)
{
	Wait = FMath::Max(Wait, Longer);
	Seconds = 0.0f;
	Frames = 0;
}

void FRadiciQuality::Tick(float DeltaSeconds)
{
	struct FSetting
	{
		const TCHAR* Name;
		int32 Value;
	};
	struct FStep
	{
		FSetting Settings[3];
		float Lines;   // drawn at most; on a bigger screen the rest is filled in
		float Finish;  // filled in at most; on an even bigger screen that picture is stretched
	};
	static const FStep Steps[] = {
		{{{TEXT("r.AntiAliasingMethod"), 2}, {TEXT("r.Lumen.HardwareRayTracing"), 0}, {TEXT("r.RayTracing.Enable"), 0}}, 1080.0f, 2160.0f},
		{{{TEXT("r.DynamicGlobalIlluminationMethod"), 0}, {TEXT("r.ReflectionMethod"), 2}, {nullptr, 0}}, 1080.0f, 1440.0f},
		{{{TEXT("r.Shadow.Virtual.SMRT.RayCountDirectional"), 4}, {TEXT("r.Shadow.Virtual.SMRT.SamplesPerRayDirectional"), 2}, {TEXT("r.SSR.Quality"), 2}}, 800.0f, 1080.0f},
		{{{TEXT("r.Shadow.Virtual.ResolutionLodBiasDirectional"), 1}, {TEXT("r.SSR.Quality"), 1}, {nullptr, 0}}, 650.0f, 1000.0f}};
	constexpr int32 Last = UE_ARRAY_COUNT(Steps);
	constexpr float Enough = 36.0f;  // frames a second

	int32 Wanted = Fixed >= 0 ? FMath::Min(Fixed, Last) : FMath::Max(Down, GRHIDeviceIsIntegrated ? 2 : 0);
	Wait -= DeltaSeconds;
#if WITH_EDITOR
	if (GShaderCompilingManager && GShaderCompilingManager->IsCompiling())
	{
		Excuse(2.5f);  // the first start of all prepares the materials: slow, but only once
	}
#endif
	if (Fixed < 0 && Wanted == Down && Down < Last && Wait <= 0.0f && DeltaSeconds < 0.12f)  // longer frames are loading, not drawing
	{
		Seconds += DeltaSeconds;
		++Frames;
		if (Seconds > 2.5f)
		{
			if (Frames < Enough * Seconds)
			{
				++Wanted;
				UE_LOG(LogRadici, Display, TEXT("Picture quality: %.0f frames a second are too few"), Frames / Seconds);
			}
			Seconds = 0.0f;
			Frames = 0;
		}
	}
	while (Down < Wanted)
	{
		for (const FSetting& Setting : Steps[Down].Settings)
		{
			if (Setting.Name)
			{
				Set(Setting.Name, static_cast<float>(Setting.Value));
			}
		}
		++Down;
		Wait = 2.5f;
		UE_LOG(LogRadici, Display, TEXT("Picture quality: step %d down"), Down);
	}
	FVector2D Window(0.0, 0.0);
	if (Down > 0 && GEngine && GEngine->GameViewport)
	{
		GEngine->GameViewport->GetViewportSize(Window);
	}
	if (Window.Y > 0.0)
	{
		const FStep& Step = Steps[Down - 1];
		const float Finish = FMath::Min(Step.Finish, static_cast<float>(Window.Y));
		const float NewPercent = 100.0f * FMath::Min(Step.Lines / Finish, 1.0f);
		const float NewStretch = FMath::Max(100.0f * Finish / static_cast<float>(Window.Y), 40.0f);
		if (!FMath::IsNearlyEqual(NewPercent, Percent, 0.5f) || !FMath::IsNearlyEqual(NewStretch, Stretch, 0.5f))
		{
			Percent = NewPercent;
			Stretch = NewStretch;
			Set(TEXT("r.ScreenPercentage"), Percent);
			Set(TEXT("r.SecondaryScreenPercentage.GameViewport"), Stretch);
		}
	}
}
