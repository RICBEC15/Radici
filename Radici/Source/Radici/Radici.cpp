#include "Radici.h"

#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "Framework/Application/SlateApplication.h"
#include "Misc/CoreDelegates.h"
#include "Modules/ModuleManager.h"
#include "UnrealEngine.h"
#include "Widgets/SWindow.h"

DEFINE_LOG_CATEGORY(LogRadici);

namespace
{
	// The size of a window is asked for as if the display had no scale. Where Windows draws everything larger (150%, 200%)
	// the 1280x720 of the editor's Standalone would be a tiny window, with texts nobody can read: it grows as much.
	void GrowWindow()
	{
		const TSharedPtr<SWindow> Window = GEngine && GEngine->GameViewport ? GEngine->GameViewport->GetWindow() : nullptr;
		if (!Window.IsValid() || Window->GetWindowMode() != EWindowMode::Windowed || FSlateApplication::Get().IsRenderingOffScreen())
		{
			return;
		}
		const FVector2D Size(Window->GetClientSizeInScreen());
		const FVector2D Desk(FSlateApplication::Get().GetWorkArea(Window->GetRectInScreen()).GetSize());
		const double Scale = FMath::Min3(static_cast<double>(Window->GetDPIScaleFactor()), Desk.X / Size.X, Desk.Y / Size.Y);
		if (Scale > 1.0)
		{
			FSystemResolution::RequestResolutionChange(FMath::FloorToInt32(Size.X * Scale), FMath::FloorToInt32(Size.Y * Scale), EWindowMode::Windowed);
		}
	}
}

class FRadiciModule : public FDefaultGameModuleImpl
{
public:
	virtual void StartupModule() override
	{
		FCoreDelegates::OnFEngineLoopInitComplete.AddStatic(&GrowWindow);
	}
};

IMPLEMENT_PRIMARY_GAME_MODULE(FRadiciModule, Radici, "Radici");
