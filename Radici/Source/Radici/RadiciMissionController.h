#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"

#include "radici/sim/mission_bot.hpp"
#include "radici/sim/missions.hpp"
#include "radici/sim/simulation.hpp"

#include <map>
#include <memory>
#include <string>

#include "RadiciMissionController.generated.h"

class ARadiciMissionStage;
class SWidget;
struct FRadiciMissionView;

/**
 * Plays the story: film, mission, result, next mission. Reads the keys, moves the player, asks the
 * simulation core what happened, and saves at every checkpoint. The rules are all in sim/.
 */
UCLASS()
class RADICI_API ARadiciMissionController : public APlayerController
{
	GENERATED_BODY()

public:
	ARadiciMissionController();

	virtual void Tick(float DeltaSeconds) override;

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	enum class EScreen : uint8 { Error, Film, Mission, Result, End };

	bool LoadScripts(FString& OutError);
	void LoadWorld();
	void SaveWorld();
	void StartOver();
	FString SavePath() const;

	void StartNext();
	void StartFilm(const radici::sim::FilmDef& Film);
	void StartMission();
	void FinishMission();

	void TickFilm(float DeltaSeconds);
	void Cut();
	void TickMission(float DeltaSeconds);
	void TickPause();
	void ReadEvents();
	void TickLines(float DeltaSeconds);
	void FillGoals();
	void ShowCard(const FString& Title, const FString& Text, const FString& Keys);
	void Say(const FString& Line);
	bool AnyPressed(std::initializer_list<FKey> Keys) const;
	bool AnyDown(std::initializer_list<FKey> Keys) const;
	FString HintTo(const radici::sim::MissionObjectiveDef& Objective) const;

	// -RadiciQuality=<0 to 4> keeps one step of picture quality; without it the game finds its own.
	void TickQuality(float DeltaSeconds);

	// An unattended run for checks: -RadiciAutoplay [-RadiciSpeed=20] [-RadiciShots=<folder>] [-RadiciEvery=<seconds>]
	void TickAutoplay(float DeltaSeconds);
	void TakeShot(const FString& Name);

	UPROPERTY()
	TObjectPtr<ARadiciMissionStage> Stage;

	TSharedPtr<FRadiciMissionView> View;
	TSharedPtr<SWidget> Hud;

	radici::sim::MissionCampaign Campaign;
	std::map<std::string, radici::sim::FilmDef> Films;
	std::unique_ptr<radici::sim::Simulation> World;
	std::unique_ptr<radici::sim::MissionRun> Run;

	EScreen Screen = EScreen::Error;
	bool bPaused = false;
	float StartOverHeld = 0.0f;

	const radici::sim::FilmDef* Film = nullptr;
	const radici::sim::FilmShot* ShotShown = nullptr;
	float FilmSeconds = 0.0f;

	FVector2D Place = FVector2D::ZeroVector;
	float ViewYaw = 0.0f;
	float ViewPitch = -12.0f;
	float BodyYaw = 0.0f;
	bool bCrouch = false;
	TArray<FString> Lines;
	float LineSeconds = 0.0f;
	float NoticeSeconds = 0.0f;
	float PhaseSeconds = 0.0f;

	int32 QualityFixed = -1, QualityStep = 0, QualityFrames = 0;
	float QualityWait = 4.0f, QualitySeconds = 0.0f, QualityPercent = 0.0f, QualityStretch = 0.0f;
	TMap<FString, float> QualityBefore;  // the settings it found

	bool bAutoplay = false;
	float AutoplaySpeed = 20.0f;
	FString ShotFolder;
	float ShotEvery = 0.0f, ShotWait = 0.0f;
	FString PendingShot;
	float PendingShotDelay = 0.0f;
	int32 ShotsTaken = 0;
	float AutoplayWait = 0.0f;
	int32 FramesDrawn = 0;
	double DrawnSeconds = 0.0;
	radici::sim::MissionBot Bot{{true, false, false, 1}};
};
