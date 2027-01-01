#include "RadiciMissionController.h"

#include "Radici.h"
#include "RadiciMissionStage.h"
#include "RadiciMissionView.h"
#include "SRadiciMissionHud.h"

#include "Camera/PlayerCameraManager.h"
#include "Engine/GameViewportClient.h"
#include "Engine/World.h"
#include "GameFramework/PlayerInput.h"
#include "HAL/FileManager.h"
#include "HAL/IConsoleManager.h"
#include "HAL/PlatformMisc.h"
#include "InputCoreTypes.h"
#include "Misc/CommandLine.h"
#include "Misc/DateTime.h"
#include "Misc/FileHelper.h"
#include "Misc/Parse.h"
#include "Misc/Paths.h"
#include "RHIGlobals.h"
#include "ShaderCompiler.h"
#include "UnrealClient.h"

using namespace radici::sim;

namespace
{
	constexpr float WalkSpeed = 300.0f, RunSpeed = 600.0f, CrouchSpeed = 150.0f;  // cm/s, as the bot and the sim expect

	// The opening in order. The checker (tools/missions) keeps the files and the sequence in step.
	const TCHAR* const MissionFiles[] = {
		TEXT("e1-m01-first-light"), TEXT("e1-m02-the-cold-night"), TEXT("e1-m03-tracks-in-the-mud"),
		TEXT("e1-m04-gifts-at-the-stone"), TEXT("e1-m05-the-child-in-the-reeds")};
	const TCHAR* const FilmFiles[] = {TEXT("e1-f01-waking")};

	FString ToString(const std::string& Utf8)
	{
		return FString(UTF8_TO_TCHAR(Utf8.c_str()));
	}

	bool ReadScript(const TCHAR* Name, std::string& Out, FString& OutError)
	{
		const FString Path = FPaths::ConvertRelativePathToFull(FPaths::Combine(FPaths::ProjectDir(), TEXT("../data/missions/era1"), FString(Name) + TEXT(".json")));
		TArray<uint8> Bytes;
		if (!FFileHelper::LoadFileToArray(Bytes, *Path))
		{
			OutError = FString::Printf(TEXT("Can't read %s"), *Path);
			return false;
		}
		Out.assign(reinterpret_cast<const char*>(Bytes.GetData()), static_cast<size_t>(Bytes.Num()));
		return true;
	}

	FString NameOf(const std::string& Who)
	{
		return Who == "C006" ? TEXT("Oru") : Who == "C026" ? TEXT("Hollo") : TEXT("The band");
	}
}

ARadiciMissionController::ARadiciMissionController()
{
	PrimaryActorTick.bCanEverTick = true;
	bAutoManageActiveCameraTarget = false;
}

void ARadiciMissionController::BeginPlay()
{
	Super::BeginPlay();
	UWorld* GameWorld = GetWorld();
	if (!IsLocalController() || !GameWorld)
	{
		return;
	}
	View = MakeShared<FRadiciMissionView>();
	FParse::Value(FCommandLine::Get(), TEXT("RadiciQuality="), QualityFixed);
	bAutoplay = FParse::Param(FCommandLine::Get(), TEXT("RadiciAutoplay"));
	FParse::Value(FCommandLine::Get(), TEXT("RadiciSpeed="), AutoplaySpeed);
	FParse::Value(FCommandLine::Get(), TEXT("RadiciShots="), ShotFolder);
	FParse::Value(FCommandLine::Get(), TEXT("RadiciEvery="), ShotEvery);

	FActorSpawnParameters Parameters;
	Parameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	Stage = GameWorld->SpawnActor<ARadiciMissionStage>(ARadiciMissionStage::StaticClass(), FTransform::Identity, Parameters);
	SetViewTarget(Stage.Get());
	if (UGameViewportClient* ViewportClient = GameWorld->GetGameViewport())
	{
		Hud = SNew(SRadiciMissionHud).View(View);
		ViewportClient->AddViewportWidgetContent(Hud.ToSharedRef(), 10);
	}
	SetInputMode(FInputModeGameOnly());
	bShowMouseCursor = false;
	GAreScreenMessagesEnabled = false;  // the engine's own notes, such as shaders being prepared

	FString Error;
	if (!LoadScripts(Error))
	{
		UE_LOG(LogRadici, Error, TEXT("Missions: %s"), *Error);
		ShowCard(TEXT("The story can't start"), Error, FString());
		return;
	}
	LoadWorld();
	StartNext();
}

void ARadiciMissionController::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (Hud.IsValid())
	{
		if (UWorld* GameWorld = GetWorld())
		{
			if (UGameViewportClient* ViewportClient = GameWorld->GetGameViewport())
			{
				ViewportClient->RemoveViewportWidgetContent(Hud.ToSharedRef());
			}
		}
		Hud.Reset();
	}
	// Inside the Unreal editor these would outlive the game.
	for (const TPair<FString, float>& Each : QualityBefore)
	{
		if (IConsoleVariable* Variable = IConsoleManager::Get().FindConsoleVariable(*Each.Key))
		{
			Variable->Set(Each.Value, ECVF_SetByCode);
		}
	}
	GAreScreenMessagesEnabled = true;
	Super::EndPlay(EndPlayReason);
}

// ---------------------------------------------------------------------------
// Scripts and saves
// ---------------------------------------------------------------------------
bool ARadiciMissionController::LoadScripts(FString& OutError)
{
	std::string Text, Error;
	for (const TCHAR* Name : FilmFiles)
	{
		FilmDef Loaded;
		if (!ReadScript(Name, Text, OutError))
		{
			return false;
		}
		if (!loadFilm(Text, Loaded, Error))
		{
			OutError = ToString(Error);
			return false;
		}
		const std::string Id = Loaded.id;
		Films[Id] = MoveTemp(Loaded);
	}
	for (const TCHAR* Name : MissionFiles)
	{
		MissionDef Loaded;
		if (!ReadScript(Name, Text, OutError))
		{
			return false;
		}
		if (!loadMission(Text, Loaded, Error))
		{
			OutError = ToString(Error);
			return false;
		}
		Campaign.add(MoveTemp(Loaded));
	}
	return true;
}

FString ARadiciMissionController::SavePath() const
{
	return FPaths::ConvertRelativePathToFull(FPaths::Combine(FPaths::ProjectSavedDir(), TEXT("Story"), bAutoplay ? TEXT("autoplay.radici") : TEXT("story.radici")));
}

void ARadiciMissionController::LoadWorld()
{
	TArray<uint8> Bytes;
	if (!bAutoplay && FPaths::FileExists(SavePath()) && FFileHelper::LoadFileToArray(Bytes, *SavePath()))
	{
		std::string Error;
		std::optional<Simulation> Loaded = Simulation::load(std::vector<uint8_t>(Bytes.GetData(), Bytes.GetData() + Bytes.Num()), &Error);
		if (Loaded)
		{
			World = std::make_unique<Simulation>(MoveTemp(*Loaded));
			return;
		}
		// Keep the file that can't be read: it may be from a newer version.
		UE_LOG(LogRadici, Warning, TEXT("Story save not readable (%s), starting a new story"), *ToString(Error));
		IFileManager::Get().Move(*(SavePath() + TEXT(".bad")), *SavePath());
	}
	WorldConfig Config;
	Config.seed = bAutoplay ? 42ull : static_cast<uint64>(FDateTime::UtcNow().GetTicks());
	World = std::make_unique<Simulation>(Config);
}

void ARadiciMissionController::SaveWorld()
{
	const std::vector<uint8_t> Bytes = World->save();
	const FString Target = SavePath(), Fresh = Target + TEXT(".new");
	IFileManager::Get().MakeDirectory(*FPaths::GetPath(Target), true);
	// Written next to the old save first, so a crash never leaves half a file.
	if (!FFileHelper::SaveArrayToFile(TArrayView<const uint8>(Bytes.data(), static_cast<int32>(Bytes.size())), *Fresh) ||
		!IFileManager::Get().Move(*Target, *Fresh))
	{
		UE_LOG(LogRadici, Error, TEXT("Could not save the story to %s"), *Target);
		View->Notice = FText::FromString(TEXT("Could not save"));
		NoticeSeconds = 5.0f;
	}
}

// The old story is kept as a backup.
void ARadiciMissionController::StartOver()
{
	IFileManager::Get().Move(*(SavePath() + TEXT(".bak")), *SavePath());
	Run.reset();
	LoadWorld();
	bPaused = false;
	Stage->Pause(false);
	StartNext();
}

// ---------------------------------------------------------------------------
// Film, mission, result
// ---------------------------------------------------------------------------
void ARadiciMissionController::StartNext()
{
	ShowCard(FString(), FString(), FString());
	View->bPlaying = false;
	View->bFilm = false;
	View->Black = 0.0f;
	const MissionDef* Next = Campaign.next(World->missionLog());
	if (!Next)
	{
		Screen = EScreen::End;
		if (!Run)
		{
			// The story was over when the game was opened: the last place stands behind the card.
			Run = std::make_unique<MissionRun>(Campaign.missions().back(), World->world().seed);
			Stage->BuildWorld(*Run);
			Place = FVector2D(Run->player().x, Run->player().y);
			BodyYaw = ViewYaw = 0.0f;
			Cut();
		}
		ShowCard(TEXT("To be continued"), TEXT("The band has a place for you now, or nearly. What Oru decides is the next mission, and it is not built yet."), TEXT("P: menu"));
		return;
	}
	const auto Found = Films.find(Next->filmBefore);
	const bool bResuming = World->missionLog().checkpoint.mission == contentId(Next->id);
	if (Found != Films.end() && !bResuming)
	{
		StartFilm(Found->second);
	}
	else
	{
		StartMission();
	}
}

void ARadiciMissionController::StartFilm(const FilmDef& Which)
{
	Film = &Which;
	FilmSeconds = 0.0f;
	Screen = EScreen::Film;
	// The film is shot on the set of the mission it opens, without touching that mission's progress.
	const MissionRun Set(*Campaign.next(World->missionLog()), World->world().seed);
	Stage->BuildWorld(Set);
	Stage->ShowRun(Set, 0.0f);
	Stage->Hush(0.0f);  // the film has its own sounds
	ShotShown = nullptr;
	View->bFilm = true;
	UE_LOG(LogRadici, Display, TEXT("Film %s %s"), *ToString(Which.id), *ToString(Which.title));
}

void ARadiciMissionController::StartMission()
{
	const MissionDef& Def = *Campaign.next(World->missionLog());
	Run = std::make_unique<MissionRun>(Campaign.begin(Def, *World));
	Screen = EScreen::Mission;
	Stage->BuildWorld(*Run);
	View->bPlaying = true;
	View->bFilm = false;
	View->Black = bAutoplay ? 0.0f : 1.7f;  // longer than it takes to fade: the light settles behind it
	Cut();
	View->Mission = FText::FromString(ToString(Def.title));
	Lines.Reset();
	LineSeconds = 0.0f;
	View->Line = FText::GetEmpty();
	UE_LOG(LogRadici, Display, TEXT("Mission %s %s, phase %d"), *ToString(Def.id), *ToString(Def.title), static_cast<int32>(Run->phaseIndex()));
}

void ARadiciMissionController::FinishMission()
{
	const MissionEndingDef& Ending = Run->ending();
	const MissionDef& Def = Run->def();
	Campaign.complete(*Run, *World);
	SaveWorld();
	FString Text = ToString(Def.line(Ending.text));
	FString Gains;
	for (const std::string& Skill : Ending.skills)
	{
		Gains += FString::Printf(TEXT("\nLearned: %s"), *ToString(Skill));
	}
	for (const auto& Entry : Ending.trust)
	{
		Gains += FString::Printf(TEXT("\n%s trusts you a little more"), *NameOf(Entry.first));
	}
	if (Ending.influencePct > 0)
	{
		Gains += TEXT("\nYour influence on the band grows");
	}
	if (!Gains.IsEmpty())
	{
		Text += TEXT("\n") + Gains;
	}
	UE_LOG(LogRadici, Display, TEXT("Mission %s finished: %s after %d s, %d setbacks, %.0f frames a second"), *ToString(Def.id), *ToString(Ending.id), Run->playedMs() / 1000, Run->setbacks(), FramesDrawn / FMath::Max(DrawnSeconds, 0.001));
	FramesDrawn = 0;
	DrawnSeconds = 0.0;
	Screen = EScreen::Result;
	View->bPlaying = false;
	ShowCard(ToString(Def.title), Text, TEXT("Enter: continue"));
	AutoplayWait = 1.5f;
}

void ARadiciMissionController::ShowCard(const FString& Title, const FString& Text, const FString& Keys)
{
	View->CardTitle = FText::FromString(Title);
	View->CardText = FText::FromString(Text);
	View->CardKeys = FText::FromString(Keys);
}

// ---------------------------------------------------------------------------
// Every frame
// ---------------------------------------------------------------------------
bool ARadiciMissionController::AnyPressed(std::initializer_list<FKey> Keys) const
{
	for (const FKey& Key : Keys)
	{
		if (WasInputKeyJustPressed(Key))
		{
			return true;
		}
	}
	return false;
}

bool ARadiciMissionController::AnyDown(std::initializer_list<FKey> Keys) const
{
	for (const FKey& Key : Keys)
	{
		if (IsInputKeyDown(Key))
		{
			return true;
		}
	}
	return false;
}

void ARadiciMissionController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (!View.IsValid() || !World || Screen == EScreen::Error)
	{
		return;
	}
	TickQuality(DeltaSeconds);
	if (NoticeSeconds > 0.0f && (NoticeSeconds -= DeltaSeconds) <= 0.0f)
	{
		View->Notice = FText::GetEmpty();
	}
	if (bAutoplay)
	{
		TickAutoplay(DeltaSeconds);
	}
	else if (AnyPressed({EKeys::P, EKeys::Escape, EKeys::Gamepad_Special_Right}))
	{
		bPaused = !bPaused;
		Stage->Pause(bPaused);
		StartOverHeld = 0.0f;
		if (!bPaused)
		{
			ShowCard(FString(), FString(), FString());
			if (Screen == EScreen::Result || Screen == EScreen::End)
			{
				StartNext();
				return;
			}
		}
	}
	if (bPaused)
	{
		TickPause();
		return;
	}
	switch (Screen)
	{
	case EScreen::Film:
		TickFilm(DeltaSeconds);
		break;
	case EScreen::Mission:
		TickMission(DeltaSeconds);
		break;
	case EScreen::Result:
	case EScreen::End:
		// The world goes on behind the card.
		if (Run)
		{
			Stage->ShowRun(*Run, DeltaSeconds);
			Stage->SetPlayer(Place, BodyYaw, false, 0.0f, DeltaSeconds);
			Stage->FollowPlayer(ViewYaw, ViewPitch, DeltaSeconds);
		}
		if (Screen == EScreen::Result && AnyPressed({EKeys::Enter, EKeys::SpaceBar, EKeys::Gamepad_FaceButton_Bottom}))
		{
			StartNext();
		}
		break;
	default:
		break;
	}
}

// The best picture this computer can draw at a good pace. It starts from the project's settings, or two steps down on a
// graphics chip inside the processor, and goes down a step when a few seconds in a row are too slow. It never goes back
// up, so nothing flickers between two looks.
void ARadiciMissionController::TickQuality(float DeltaSeconds)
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

	int32 Wanted = QualityFixed >= 0 ? FMath::Min(QualityFixed, Last) : FMath::Max(QualityStep, GRHIDeviceIsIntegrated ? 2 : 0);
	QualityWait -= DeltaSeconds;
#if WITH_EDITOR
	if (GShaderCompilingManager && GShaderCompilingManager->IsCompiling())
	{
		QualityWait = 2.5f;  // the first start of all prepares the materials: slow, but only once
		QualitySeconds = 0.0f;
		QualityFrames = 0;
	}
#endif
	if (QualityFixed < 0 && Wanted == QualityStep && QualityStep < Last && QualityWait <= 0.0f && DeltaSeconds < 0.12f)  // longer frames are loading, not drawing
	{
		QualitySeconds += DeltaSeconds;
		++QualityFrames;
		if (QualitySeconds > 2.5f)
		{
			if (QualityFrames < Enough * QualitySeconds)
			{
				++Wanted;
				UE_LOG(LogRadici, Display, TEXT("Picture quality: %.0f frames a second are too few"), QualityFrames / QualitySeconds);
			}
			QualitySeconds = 0.0f;
			QualityFrames = 0;
		}
	}
	const auto Set = [this](const TCHAR* Name, float Value)
	{
		if (IConsoleVariable* Variable = IConsoleManager::Get().FindConsoleVariable(Name))
		{
			QualityBefore.FindOrAdd(Name, Variable->GetFloat());
			Variable->Set(Value, ECVF_SetByCode);
		}
	};
	while (QualityStep < Wanted)
	{
		for (const FSetting& Setting : Steps[QualityStep].Settings)
		{
			if (Setting.Name)
			{
				Set(Setting.Name, static_cast<float>(Setting.Value));
			}
		}
		++QualityStep;
		QualityWait = 2.5f;
		UE_LOG(LogRadici, Display, TEXT("Picture quality: step %d down"), QualityStep);
	}
	FVector2D Window(0.0, 0.0);
	if (QualityStep > 0 && GEngine && GEngine->GameViewport)
	{
		GEngine->GameViewport->GetViewportSize(Window);
	}
	if (Window.Y > 0.0)
	{
		const FStep& Step = Steps[QualityStep - 1];
		const float Finish = FMath::Min(Step.Finish, static_cast<float>(Window.Y));
		const float Percent = 100.0f * FMath::Min(Step.Lines / Finish, 1.0f);
		const float Stretch = FMath::Max(100.0f * Finish / static_cast<float>(Window.Y), 40.0f);
		if (!FMath::IsNearlyEqual(Percent, QualityPercent, 0.5f) || !FMath::IsNearlyEqual(Stretch, QualityStretch, 0.5f))
		{
			QualityPercent = Percent;
			QualityStretch = Stretch;
			Set(TEXT("r.ScreenPercentage"), Percent);
			Set(TEXT("r.SecondaryScreenPercentage.GameViewport"), Stretch);
		}
	}
}

void ARadiciMissionController::TickPause()
{
	ShowCard(TEXT("Paused"),
		TEXT("Move: W A S D or left stick\nLook: mouse or right stick\nRun: Shift or left trigger\nCrouch: C or Ctrl, B on a gamepad\nAct: hold E, or X on a gamepad\nAnswer: 1 2 3, or the D-pad\n\nProgress is saved at every checkpoint."),
		TEXT("P: back    Q: quit    hold N: start over"));
	if (AnyPressed({EKeys::Q}))
	{
		ConsoleCommand(TEXT("quit"));
	}
	StartOverHeld = AnyDown({EKeys::N}) ? StartOverHeld + GetWorld()->GetDeltaSeconds() : 0.0f;
	if (StartOverHeld > 1.5f)
	{
		StartOver();
	}
}

// Nothing of the last picture may shine through the next one.
void ARadiciMissionController::Cut()
{
	if (PlayerCameraManager)
	{
		PlayerCameraManager->SetGameCameraCutThisFrame();
	}
}

void ARadiciMissionController::TickFilm(float DeltaSeconds)
{
	FilmSeconds += DeltaSeconds;
	float Into = FilmSeconds;
	const FilmShot* Shot = nullptr;
	for (const FilmShot& Candidate : Film->shots)
	{
		if (Into < Candidate.ms / 1000.0f)
		{
			Shot = &Candidate;
			break;
		}
		Into -= Candidate.ms / 1000.0f;
	}
	const bool bSkipped = AnyPressed({EKeys::Enter, EKeys::SpaceBar, EKeys::Gamepad_FaceButton_Bottom});
	if (!Shot || bSkipped)
	{
		const FString Summary = ToString(Film->summary);
		View->Caption = View->Sound = FText::GetEmpty();
		StartMission();
		if (bSkipped)
		{
			Lines.Insert(Summary, 0);
		}
		return;
	}
	const float Length = Shot->ms / 1000.0f;
	const float Along = FMath::SmoothStep(0.0f, 1.0f, Into / Length);
	Stage->ShowShot(*Shot, Along, DeltaSeconds);
	if (ShotShown != Shot)
	{
		ShotShown = Shot;
		Cut();
	}
	float Black = Shot->look == "black" ? 1.0f : 0.0f;
	if (Shot->fadeInMs > 0)
	{
		Black = FMath::Max(Black, 1.0f - Into * 1000.0f / Shot->fadeInMs);
	}
	if (Shot->fadeOutMs > 0)
	{
		Black = FMath::Max(Black, 1.0f - (Length - Into) * 1000.0f / Shot->fadeOutMs);
	}
	View->Black = FMath::Clamp(Black, 0.0f, 1.0f);
	View->Caption = FText::FromString(ToString(Shot->caption));
	View->Sound = FText::FromString(Shot->sound.empty() ? FString() : TEXT("[") + ToString(Shot->sound) + TEXT("]"));
}

void ARadiciMissionController::TickMission(float DeltaSeconds)
{
	if (Run->teleported())
	{
		Place = FVector2D(Run->player().x, Run->player().y);
		Cut();
	}

	float Speed = 0.0f;
	MissionInput Input;
	if (bAutoplay)
	{
		// Many small steps per frame when it goes faster than the clock: the same rules.
		for (int32 Left = FMath::Max(1, FMath::RoundToInt32(DeltaSeconds * AutoplaySpeed * 1000.0f)); Left > 0 && !Run->finished();)
		{
			const int32 Step = FMath::Min<int32>(Left, kMissionStepMs);
			Left -= Step;
			Input = Bot.play(*Run, Step);
			const FVector2D Move = FVector2D(Input.at.x, Input.at.y) - FVector2D(Run->player().x, Run->player().y);
			if (!Move.IsZero())
			{
				BodyYaw = static_cast<float>(FMath::RadiansToDegrees(FMath::Atan2(Move.Y, Move.X)));
				Speed = FMath::Min(static_cast<float>(Move.Size()) * 1000.0f / Step, RunSpeed);
			}
			Run->advance(Input, Step);
			Campaign.sync(*Run, *World);
			ReadEvents();
		}
		Place = FVector2D(Run->player().x, Run->player().y);
		// It looks where it goes or, hidden, at whoever it hides from.
		float Wanted = BodyYaw;
		double Nearest = 9000.0;
		for (size_t Index = 0; Run->hidden() && Index < Run->agents().size(); ++Index)
		{
			const FVector2D To = FVector2D(Run->agents()[Index].at.x, Run->agents()[Index].at.y) - Place;
			if (Run->agentPresent(Index) && To.Size() < Nearest)
			{
				Nearest = To.Size();
				Wanted = static_cast<float>(FMath::RadiansToDegrees(FMath::Atan2(To.Y, To.X)));
			}
		}
		ViewYaw = FMath::FixedTurn(ViewYaw, Wanted, 140.0f * DeltaSeconds);
		bCrouch = Input.crouch;
	}
	else
	{
		float MouseX = 0.0f, MouseY = 0.0f;
		GetInputMouseDelta(MouseX, MouseY);
		auto Stick = [this](const FKey& Key)
		{
			const float Value = GetInputAnalogKeyState(Key);
			return FMath::Abs(Value) > 0.2f ? Value : 0.0f;
		};
		ViewYaw += MouseX * 2.0f + Stick(EKeys::Gamepad_RightX) * 130.0f * DeltaSeconds;
		ViewPitch = FMath::Clamp(ViewPitch + MouseY * 2.0f + Stick(EKeys::Gamepad_RightY) * 90.0f * DeltaSeconds, -60.0f, 35.0f);

		FVector2D Wish(Stick(EKeys::Gamepad_LeftY), Stick(EKeys::Gamepad_LeftX));
		Wish.X += (AnyDown({EKeys::W, EKeys::Up}) ? 1.0 : 0.0) - (AnyDown({EKeys::S, EKeys::Down}) ? 1.0 : 0.0);
		Wish.Y += (AnyDown({EKeys::D, EKeys::Right}) ? 1.0 : 0.0) - (AnyDown({EKeys::A, EKeys::Left}) ? 1.0 : 0.0);
		if (AnyPressed({EKeys::C, EKeys::Gamepad_FaceButton_Right}))
		{
			bCrouch = !bCrouch;
		}
		Input.crouch = bCrouch || AnyDown({EKeys::LeftControl});
		const bool bRun = AnyDown({EKeys::LeftShift, EKeys::Gamepad_LeftTrigger}) && !Input.crouch;
		const double Amount = FMath::Min(Wish.Size(), 1.0);
		if (Amount > 0.01)
		{
			Speed = static_cast<float>(Amount) * (Input.crouch ? CrouchSpeed : bRun ? RunSpeed : WalkSpeed);
			const FVector2D Direction = Wish.GetSafeNormal().GetRotated(ViewYaw);
			Place = Stage->Walk(Place, Place + Direction * Speed * DeltaSeconds);
			BodyYaw = FMath::FixedTurn(BodyYaw, static_cast<float>(FMath::RadiansToDegrees(FMath::Atan2(Direction.Y, Direction.X))), 540.0f * DeltaSeconds);
		}
		const double Edge = Run->def().halfSize;
		Place.X = FMath::Clamp(Place.X, -Edge, Edge);
		Place.Y = FMath::Clamp(Place.Y, -Edge, Edge);
		Input.at = {FMath::RoundToInt32(Place.X), FMath::RoundToInt32(Place.Y)};
		Input.use = AnyDown({EKeys::E, EKeys::Gamepad_FaceButton_Left});

		const size_t Open = Run->choiceObjective();
		if (Open != SIZE_MAX)
		{
			const MissionObjectiveDef& Objective = Run->phase().objectives[Open];
			const FKey Keys[][3] = {{EKeys::One, EKeys::NumPadOne, EKeys::Gamepad_DPad_Left}, {EKeys::Two, EKeys::NumPadTwo, EKeys::Gamepad_DPad_Up}, {EKeys::Three, EKeys::NumPadThree, EKeys::Gamepad_DPad_Right}, {EKeys::Four, EKeys::NumPadFour, EKeys::Gamepad_DPad_Down}};
			const std::string Id = Objective.id;
			const size_t Count = FMath::Min<size_t>(Objective.options.size(), UE_ARRAY_COUNT(Keys));
			for (size_t Option = 0; Option < Count; ++Option)
			{
				if (AnyPressed({Keys[Option][0], Keys[Option][1], Keys[Option][2]}))
				{
					Run->choose(Id, Option);
					Stage->PlaySound(TEXT("ui_choice"), 0.5f);
					break;
				}
			}
		}
		Run->advance(Input, FMath::Max(1, FMath::RoundToInt32(DeltaSeconds * 1000.0f)));
		Campaign.sync(*Run, *World);
		ReadEvents();
	}

	PhaseSeconds += DeltaSeconds;
	View->Black = FMath::Max(View->Black - DeltaSeconds * 0.8f, 0.0f);
	++FramesDrawn;
	DrawnSeconds += DeltaSeconds;
	Stage->ShowRun(*Run, DeltaSeconds);
	Stage->SetPlayer(Place, BodyYaw, bCrouch || Input.crouch, Speed, DeltaSeconds);
	Stage->FollowPlayer(ViewYaw, ViewPitch, DeltaSeconds);
	TickLines(DeltaSeconds);
	if (Run->finished())
	{
		FinishMission();
		return;
	}
	FillGoals();
}

void ARadiciMissionController::ReadEvents()
{
	for (const MissionEvent& Event : Run->takeEvents())
	{
		const FString Key = ToString(Event.key);
		Stage->Hear(*Run, Event);
		switch (Event.kind)
		{
		case MissionEventKind::Say:
			Say(ToString(Run->def().line(Event.key)));
			break;
		case MissionEventKind::PhaseOpened:
			PhaseSeconds = 0.0f;
			if (bAutoplay)
			{
				UE_LOG(LogRadici, Display, TEXT("  phase %s at %d s"), *Key, Run->playedMs() / 1000);
				PendingShot = ToString(Run->def().id) + TEXT("-") + Key;
				PendingShotDelay = 1.0f;
			}
			break;
		case MissionEventKind::Checkpoint:
			Campaign.sync(*Run, *World);
			SaveWorld();
			View->Notice = FText::FromString(TEXT("Checkpoint saved"));
			NoticeSeconds = 2.5f;
			break;
		case MissionEventKind::Setback:
			View->Black = bAutoplay ? 0.0f : 1.0f;
			Say(Key == TEXT("cold") ? TEXT("The cold takes your legs. You wake up where you last felt safe.") : TEXT("Teeth, weight, then nothing. You wake up where you last felt safe. The wound is already closing."));
			break;
		default:
			break;
		}
	}
}

void ARadiciMissionController::Say(const FString& Line)
{
	Lines.Add(Line);
}

void ARadiciMissionController::TickLines(float DeltaSeconds)
{
	LineSeconds -= DeltaSeconds;
	if (LineSeconds > 0.0f)
	{
		return;
	}
	if (Lines.Num() == 0)
	{
		View->Line = FText::GetEmpty();
		return;
	}
	const FString Line = Lines[0];
	Lines.RemoveAt(0);
	View->Line = FText::FromString(Line);
	// Time to read it, a little less when more lines are waiting.
	LineSeconds = bAutoplay ? 0.5f : (1.8f + Line.Len() * 0.05f) * (Lines.Num() > 2 ? 0.7f : 1.0f);
}

void ARadiciMissionController::FillGoals()
{
	const MissionPhaseDef& Phase = Run->phase();
	View->Phase = FText::FromString(ToString(Run->def().line(Phase.title)));
	View->Goals.Reset();
	for (size_t Index = 0; Index < Phase.objectives.size(); ++Index)
	{
		if (!Run->objectiveActive(Index))
		{
			continue;
		}
		const MissionObjectiveDef& Objective = Phase.objectives[Index];
		FRadiciMissionView::FGoal Goal;
		Goal.Text = FText::FromString(ToString(Run->def().line(Objective.text)));
		Goal.bOptional = Objective.optional;
		FString Hint = HintTo(Objective);
		if (Objective.type == ObjectiveType::Use && Objective.count > 1)
		{
			Hint = FString::Printf(TEXT("%d/%d  %s"), Run->objectiveProgress(Index), Objective.count, *Hint);
		}
		else if (Objective.type == ObjectiveType::Watch)
		{
			Hint = FString::Printf(TEXT("%d%%  %s"), static_cast<int32>(100ll * Run->objectiveProgress(Index) / Objective.ms), *Hint);
		}
		Goal.Hint = FText::FromString(Hint);
		View->Goals.Add(Goal);
	}
	const size_t Prompt = Run->promptObjective();
	View->Prompt = Prompt == SIZE_MAX ? FText::GetEmpty() : FText::FromString(TEXT("Hold E:  ") + ToString(Run->def().line(Phase.objectives[Prompt].text)));
	View->PromptProgress = static_cast<float>(Run->promptProgress().raw) / 65536.0f;
	View->Warmth = Run->def().warmth.on ? static_cast<float>(Run->warmth().raw) / 65536.0f : -1.0f;
	View->bHidden = Run->hidden();
	View->Alert = 0.0f;
	for (size_t Index = 0; Index < Run->agents().size(); ++Index)
	{
		const MissionAgent& Agent = Run->agents()[Index];
		if (Run->agentPresent(Index) && (Agent.mood == AgentMood::Alert || Agent.mood == AgentMood::Chasing))
		{
			View->Alert = 1.0f;
		}
	}
	View->Choices.Reset();
	const size_t Open = Run->choiceObjective();
	if (Open != SIZE_MAX)
	{
		int32 Number = 0;
		for (const MissionOption& Option : Phase.objectives[Open].options)
		{
			View->Choices.Add(FText::FromString(FString::Printf(TEXT("%d   %s"), ++Number, *ToString(Run->def().line(Option.text)))));
		}
	}
}

// How far and which way. Trails and people in hiding are for the player to find; help comes after a minute.
FString ARadiciMissionController::HintTo(const MissionObjectiveDef& Objective) const
{
	if (Objective.type == ObjectiveType::Endure || Objective.target.empty())
	{
		return FString();
	}
	double Best = TNumericLimits<double>::Max();
	FVector2D Target = Place;
	bool bSecret = false;
	for (size_t Index = 0; Index < Run->entities().size(); ++Index)
	{
		const MissionEntity& Entity = Run->entities()[Index];
		const MissionEntityDef& Thing = Run->def().entities[Entity.def];
		const bool bWanted = Objective.type == ObjectiveType::Use ? Run->entityUsable(Index) : Run->entityPresent(Index);
		const double Distance = FVector2D::Distance(Place, FVector2D(Entity.at.x, Entity.at.y));
		if (Thing.id == Objective.target && bWanted && Distance < Best)
		{
			Best = Distance;
			Target = FVector2D(Entity.at.x, Entity.at.y);
			bSecret = Thing.ordered;
		}
	}
	for (size_t Index = 0; Index < Run->agents().size(); ++Index)
	{
		const MissionAgent& Agent = Run->agents()[Index];
		const MissionAgentDef& Who = Run->def().agents[Agent.def];
		if (Who.id == Objective.target && Run->agentPresent(Index))
		{
			Target = FVector2D(Agent.at.x, Agent.at.y);
			Best = FVector2D::Distance(Place, Target);
			bSecret = Who.behaviour == AgentBehaviour::Hide && Objective.type == ObjectiveType::Reach;
		}
	}
	if (Best == TNumericLimits<double>::Max() || (bSecret && PhaseSeconds < 60.0f))
	{
		return FString();
	}
	const FVector2D To = Target - Place;
	const double Angle = FRotator::NormalizeAxis(FMath::RadiansToDegrees(FMath::Atan2(To.Y, To.X)) - ViewYaw);
	static const TCHAR* const Ways[] = {TEXT("ahead"), TEXT("ahead right"), TEXT("right"), TEXT("behind right"), TEXT("behind"), TEXT("behind left"), TEXT("left"), TEXT("ahead left")};
	const int32 Way = (FMath::RoundToInt32(Angle / 45.0) + 8) % 8;
	return FString::Printf(TEXT("%d m, %s"), FMath::RoundToInt32(Best / 100.0), Ways[Way]);
}

// ---------------------------------------------------------------------------
// Unattended run
// ---------------------------------------------------------------------------
void ARadiciMissionController::TakeShot(const FString& Name)
{
	if (!ShotFolder.IsEmpty())
	{
		FScreenshotRequest::RequestScreenshot(FPaths::Combine(ShotFolder, FString::Printf(TEXT("%02d-%s.png"), ++ShotsTaken, *Name)), true, false);
	}
}

void ARadiciMissionController::TickAutoplay(float DeltaSeconds)
{
	if (!PendingShot.IsEmpty() && (PendingShotDelay -= DeltaSeconds) <= 0.0f)
	{
		TakeShot(PendingShot);
		PendingShot.Reset();
	}
	else if (ShotEvery > 0.0f && Screen == EScreen::Mission && (ShotWait += DeltaSeconds) >= ShotEvery)
	{
		ShotWait = 0.0f;
		TakeShot(ToString(Run->def().id) + TEXT("-") + ToString(Run->phase().id));
	}
	if (Screen == EScreen::Film)
	{
		// Three pictures of every shot, in an eighth of the time.
		float Start = 0.0f;
		for (const FilmShot& Shot : Film->shots)
		{
			for (const float Part : {0.15f, 0.45f, 0.75f})
			{
				const float Moment = Start + Part * Shot.ms / 1000.0f;
				if (FilmSeconds < Moment && FilmSeconds + DeltaSeconds * 8.0f >= Moment)
				{
					TakeShot(TEXT("film-") + ToString(Shot.id));
				}
			}
			Start += Shot.ms / 1000.0f;
		}
		FilmSeconds += DeltaSeconds * 7.0f;
	}
	else if (Screen == EScreen::Result)
	{
		const float Before = AutoplayWait;
		AutoplayWait -= DeltaSeconds;
		if (Before > 0.8f && AutoplayWait <= 0.8f)
		{
			TakeShot(TEXT("result"));
		}
		if (AutoplayWait <= 0.0f)
		{
			StartNext();
		}
	}
	else if (Screen == EScreen::End)
	{
		UE_LOG(LogRadici, Display, TEXT("Autoplay finished: %d missions in the log"), static_cast<int32>(World->missionLog().records.size()));
		ConsoleCommand(TEXT("quit"));
		Screen = EScreen::Error;
	}
}
