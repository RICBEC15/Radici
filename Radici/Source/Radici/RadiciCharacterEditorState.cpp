#include "RadiciCharacterEditorState.h"

#include "Radici.h"
#include "RadiciCharacterEditorTour.h"

#include "HAL/FileManager.h"
#include "HAL/PlatformTime.h"
#include "Misc/CommandLine.h"
#include "Misc/FileHelper.h"
#include "Misc/Parse.h"
#include "Misc/Paths.h"

#include <string>
#include <utility>

namespace
{
	constexpr int32 MaxNameLength = 40;

	FString Utf8ToString(const std::string& Utf8)
	{
		return FString(UTF8_TO_TCHAR(Utf8.c_str()));
	}

	std::string StringToUtf8(const FString& Source)
	{
		return std::string(TCHAR_TO_UTF8(*Source));
	}
}

FString FRadiciCharacterEditorState::ParamsPath()
{
	// The Unreal project is the Radici/ folder of the repository; the slider table is in data/ next to it.
	// ConvertRelativePathToFull also resolves the "..".
	return FPaths::ConvertRelativePathToFull(FPaths::Combine(FPaths::ProjectDir(), TEXT("../data/character/params.json")));
}

bool FRadiciCharacterEditorState::Load(FString& OutError)
{
	bLoaded = false;
	const FString TablePath = ParamsPath();
	FString FileText;
	if (!FFileHelper::LoadFileToString(FileText, *TablePath))
	{
		OutError = FString::Printf(TEXT("Can't read the slider table at %s"), *TablePath);
		return false;
	}

	radici::character::LoadResult Loaded = radici::character::load_params(StringToUtf8(FileText));
	if (!Loaded.ok)
	{
		OutError = FString::Printf(TEXT("%s: %s"), *TablePath, *Utf8ToString(Loaded.error));
		return false;
	}
	if (Loaded.table.characters.empty())
	{
		OutError = FString::Printf(TEXT("%s lists no characters"), *TablePath);
		return false;
	}

	Params = std::move(Loaded.table);
	Presets.clear();
	for (const radici::character::CharacterDef& Who : Params.characters)
	{
		Presets.push_back(radici::character::default_preset(Params, Who));
	}
	CharacterIndex = 0;
	bLoaded = true;
	MarkChanged(false);
	UE_LOG(LogRadici, Log, TEXT("Character editor: %d sliders and %d characters from %s"), NumSliders(), NumCharacters(), *TablePath);
	return true;
}

int32 FRadiciCharacterEditorState::NumCharacters() const
{
	return static_cast<int32>(Params.characters.size());
}

int32 FRadiciCharacterEditorState::NumSliders() const
{
	return static_cast<int32>(Params.sliders.size());
}

void FRadiciCharacterEditorState::SetCharacterIndex(int32 NewIndex)
{
	if (!bLoaded || NewIndex < 0 || NewIndex >= NumCharacters() || NewIndex == CharacterIndex)
	{
		return;
	}
	CharacterIndex = NewIndex;
	MarkChanged(false);
}

const radici::character::CharacterDef& FRadiciCharacterEditorState::Character() const
{
	return Params.characters[static_cast<size_t>(CharacterIndex)];
}

const radici::character::Preset& FRadiciCharacterEditorState::CurrentPreset() const
{
	return Presets[static_cast<size_t>(CharacterIndex)];
}

radici::character::Preset& FRadiciCharacterEditorState::EditedPreset()
{
	return Presets[static_cast<size_t>(CharacterIndex)];
}

bool FRadiciCharacterEditorState::IsSliderUsed(int32 Slider) const
{
	if (!bLoaded || Slider < 0 || Slider >= NumSliders())
	{
		return false;
	}
	if (Params.sliders[static_cast<size_t>(Slider)].hidden && !bShowHidden)
	{
		return false;
	}
	return Character().enabled[static_cast<size_t>(Slider)];
}

bool FRadiciCharacterEditorState::IsGroupUsed(int32 Group) const
{
	if (!bLoaded || Group < 0 || Group >= static_cast<int32>(Params.groups.size()))
	{
		return false;
	}
	const std::string& GroupId = Params.groups[static_cast<size_t>(Group)].id;
	for (int32 Slider = 0; Slider < NumSliders(); ++Slider)
	{
		if (Params.sliders[static_cast<size_t>(Slider)].group == GroupId && IsSliderUsed(Slider))
		{
			return true;
		}
	}
	return false;
}

float FRadiciCharacterEditorState::GetValue(int32 Slider) const
{
	if (!bLoaded || Slider < 0 || Slider >= NumSliders())
	{
		return 0.0f;
	}
	return CurrentPreset().values[static_cast<size_t>(Slider)];
}

float FRadiciCharacterEditorState::GetNormalized(int32 Slider) const
{
	if (!bLoaded || Slider < 0 || Slider >= NumSliders())
	{
		return 0.0f;
	}
	const radici::character::Range& Limits = Character().ranges[static_cast<size_t>(Slider)];
	const float Span = Limits.max - Limits.min;
	return Span > 0.0f ? FMath::Clamp((GetValue(Slider) - Limits.min) / Span, 0.0f, 1.0f) : 0.0f;
}

void FRadiciCharacterEditorState::SetNormalized(int32 Slider, float Normalized)
{
	if (!IsSliderUsed(Slider))
	{
		return;
	}
	const radici::character::Range& Limits = Character().ranges[static_cast<size_t>(Slider)];
	const float NewValue = FMath::Lerp(Limits.min, Limits.max, FMath::Clamp(Normalized, 0.0f, 1.0f));
	float& Stored = EditedPreset().values[static_cast<size_t>(Slider)];
	if (Stored == NewValue)
	{
		return;
	}
	Stored = NewValue;
	MarkChanged(true);
}

FText FRadiciCharacterEditorState::FormatValue(int32 Slider) const
{
	if (!bLoaded || Slider < 0 || Slider >= NumSliders())
	{
		return FText::GetEmpty();
	}
	const radici::character::SliderDef& Def = Params.sliders[static_cast<size_t>(Slider)];
	const float Amount = GetValue(Slider);
	if (Def.unit == "cm")
	{
		return FText::FromString(FString::Printf(TEXT("%d cm"), FMath::RoundToInt(Amount)));
	}
	const int32 Percent = FMath::RoundToInt(Amount * 100.0f);
	if (Def.min < 0.0f && Percent > 0)
	{
		return FText::FromString(FString::Printf(TEXT("+%d"), Percent));
	}
	return FText::FromString(FString::Printf(TEXT("%d"), Percent));
}

FString FRadiciCharacterEditorState::GetName() const
{
	return bLoaded ? Utf8ToString(CurrentPreset().name) : FString();
}

void FRadiciCharacterEditorState::SetName(const FString& NewName)
{
	if (!bLoaded)
	{
		return;
	}
	// The name doesn't change the body, so no rebuild.
	EditedPreset().name = StringToUtf8(NewName.Left(MaxNameLength).TrimStartAndEnd());
}

bool FRadiciCharacterEditorState::IsFromPhoto() const
{
	return bLoaded && CurrentPreset().from_photo();
}

void FRadiciCharacterEditorState::Randomize()
{
	if (!bLoaded)
	{
		return;
	}
	radici::character::randomize(Params, Character(), static_cast<uint64_t>(FPlatformTime::Cycles64()), EditedPreset());
	MarkChanged(false);
}

void FRadiciCharacterEditorState::ResetToDefaults()
{
	if (!bLoaded)
	{
		return;
	}
	radici::character::Preset& Edited = EditedPreset();
	radici::character::Preset Fresh = radici::character::default_preset(Params, Character());
	Fresh.name = Edited.name;
	// The photo mark is permanent: a reset keeps it.
	if (Edited.from_photo())
	{
		Fresh.mark_from_photo();
	}
	Edited = Fresh;
	MarkChanged(false);
}

FString FRadiciCharacterEditorState::SavePath() const
{
	return SavePathFor(CurrentPreset());
}

FString FRadiciCharacterEditorState::SavePathFor(const radici::character::Preset& Which) const
{
	const FString FileName = Utf8ToString(Which.character) + TEXT(".json");
	// The unattended tour keeps its characters apart from the player's.
	static const bool bTour = FRadiciCharacterEditorTour::IsWanted();
	return FPaths::ConvertRelativePathToFull(FPaths::Combine(FPaths::ProjectSavedDir(), bTour ? TEXT("Characters/Tour") : TEXT("Characters"), FileName));
}

bool FRadiciCharacterEditorState::Save(FText& OutMessage) const
{
	if (!bLoaded)
	{
		return false;
	}
	return SavePreset(CurrentPreset(), OutMessage);
}

bool FRadiciCharacterEditorState::SavePreset(const radici::character::Preset& Which, FText& OutMessage) const
{
	const FString TargetPath = SavePathFor(Which);
	IFileManager::Get().MakeDirectory(*FPaths::GetPath(TargetPath), true);
	const FString PresetJson = Utf8ToString(radici::character::write_preset(Params, Which));
	if (!FFileHelper::SaveStringToFile(PresetJson, *TargetPath, FFileHelper::EEncodingOptions::ForceUTF8WithoutBOM))
	{
		OutMessage = FText::FromString(FString::Printf(TEXT("Could not save %s"), *TargetPath));
		return false;
	}
	OutMessage = FText::FromString(FString::Printf(TEXT("Saved to %s"), *TargetPath));
	return true;
}

bool FRadiciCharacterEditorState::LoadSaved(FText& OutMessage)
{
	if (!bLoaded)
	{
		return false;
	}
	const FString SourcePath = SavePath();
	FString FileText;
	if (!FPaths::FileExists(SourcePath) || !FFileHelper::LoadFileToString(FileText, *SourcePath))
	{
		OutMessage = FText::FromString(TEXT("Nothing saved yet for this character."));
		return false;
	}

	// read_preset checks the file and moves any value back inside the character's ranges.
	radici::character::PresetResult Parsed = radici::character::read_preset(Params, StringToUtf8(FileText));
	if (!Parsed.ok)
	{
		OutMessage = FText::FromString(FString::Printf(TEXT("Could not read %s: %s"), *SourcePath, *Utf8ToString(Parsed.error)));
		return false;
	}
	int32 Found = INDEX_NONE;
	for (int32 Candidate = 0; Candidate < NumCharacters(); ++Candidate)
	{
		if (Params.characters[static_cast<size_t>(Candidate)].id == Parsed.preset.character)
		{
			Found = Candidate;
			break;
		}
	}
	if (Found == INDEX_NONE)
	{
		OutMessage = FText::FromString(FString::Printf(TEXT("%s is for another character."), *SourcePath));
		return false;
	}

	CharacterIndex = Found;
	Presets[static_cast<size_t>(Found)] = Parsed.preset;
	MarkChanged(false);
	for (const std::string& Note : Parsed.warnings)
	{
		UE_LOG(LogRadici, Warning, TEXT("%s: %s"), *SourcePath, *Utf8ToString(Note));
	}
	if (Parsed.warnings.empty())
	{
		OutMessage = FText::FromString(FString::Printf(TEXT("Loaded %s"), *SourcePath));
	}
	else
	{
		OutMessage = FText::FromString(FString::Printf(TEXT("Loaded %s, with %d correction(s): see the log."), *SourcePath, static_cast<int32>(Parsed.warnings.size())));
	}
	return true;
}

FText FRadiciCharacterEditorState::ProportionText() const
{
	if (!bLoaded)
	{
		return FText::GetEmpty();
	}
	if (ProportionRevision != Revision)
	{
		ProportionRevision = Revision;
		const radici::character::ProportionCheck Result =
			radici::character::check_proportions(radici::character::body_layout(Params, CurrentPreset()));
		if (Result.adult && Result.head_ratio > 0.0f)
		{
			CachedProportionText = FText::FromString(FString::Printf(TEXT("Adult proportions: the head is 1/%.1f of the height, the legs %d%%."),
				1.0f / Result.head_ratio, FMath::RoundToInt(Result.leg_ratio * 100.0f)));
		}
		else
		{
			CachedProportionText = FText::FromString(FString::Printf(TEXT("Not adult proportions: %s."), *Utf8ToString(Result.reason)));
		}
	}
	return CachedProportionText;
}

void FRadiciCharacterEditorState::Turn(float DeltaX, float DeltaY)
{
	// Like holding the body: drag right and its front turns right, drag down and the view looks
	// more from above.
	ModelYaw = FMath::UnwindDegrees(ModelYaw - DeltaX * 0.4f);
	CameraPitch = FMath::Clamp(CameraPitch - DeltaY * 0.15f, -35.0f, 6.0f);
}

void FRadiciCharacterEditorState::AddZoom(float Steps)
{
	Zoom = FMath::Clamp(Zoom + Steps * 0.1f, 0.0f, 1.0f);
}

void FRadiciCharacterEditorState::SetZoom(float NewZoom)
{
	Zoom = FMath::Clamp(NewZoom, 0.0f, 1.0f);
}

void FRadiciCharacterEditorState::SetAdultConfirmed(bool bConfirmed)
{
	Content.adult_confirmed = bConfirmed;
	if (!bConfirmed)
	{
		// Without the confirmation nothing adult stays open.
		bShowHidden = false;
		if (Content.level == radici::character::ContentLevel::Explicit)
		{
			Content.level = radici::character::ContentLevel::FadeToBlack;
		}
		Scene.reset();
	}
}

void FRadiciCharacterEditorState::SetContentLevel(radici::character::ContentLevel NewLevel)
{
	Content.level = NewLevel;
	Content.level = radici::character::allowed_level(Content);
	if (Content.level != radici::character::ContentLevel::Explicit)
	{
		Scene.reset();
	}
}

bool FRadiciCharacterEditorState::ToggleHiddenSliders(FText& OutMessage)
{
	if (!bLoaded)
	{
		return false;
	}
	if (!bShowHidden && !radici::character::can_show_hidden_sliders(Content))
	{
		OutMessage = FText::FromString(TEXT("Confirm that you are 18 or older (Content, below) to use Ctrl+S."));
		return false;
	}
	bShowHidden = !bShowHidden;
	OutMessage = FText::FromString(bShowHidden
		? TEXT("Intimate sliders shown at the bottom of the list (Ctrl+S hides them).")
		: TEXT("Intimate sliders hidden."));
	return true;
}

const radici::character::Preset* FRadiciCharacterEditorState::PresetFor(const char* CharacterId) const
{
	for (const radici::character::Preset& Candidate : Presets)
	{
		if (Candidate.character == CharacterId)
		{
			return &Candidate;
		}
	}
	return nullptr;
}

bool FRadiciCharacterEditorState::StartStory(FText& OutMessage)
{
	if (!bLoaded)
	{
		return false;
	}
	for (const radici::character::Preset& Which : Presets)
	{
		if (!SavePreset(Which, OutMessage))
		{
			return false;
		}
	}
	bStoryStarted = true;
	OutMessage = FText::FromString(TEXT("Both characters saved."));
	return true;
}

void FRadiciCharacterEditorState::BackToEditor()
{
	bStoryStarted = false;
	Scene.reset();
}

bool FRadiciCharacterEditorState::TryIntimacyShortcut(FText& OutMessage)
{
	const radici::character::Preset* Immortal = PresetFor("immortal");
	const radici::character::Preset* Elf = PresetFor("elf");
	if (!bLoaded || !Immortal || !Elf)
	{
		return false;
	}
	if (IsSceneOpen())
	{
		return false;
	}
	const radici::character::ShortcutResult Result =
		radici::character::check_intimacy_shortcut(Params, Content, bStoryStarted, *Immortal, *Elf);
	if (!Result.allowed)
	{
		OutMessage = FText::FromString(Utf8ToString(Result.reason));
		return false;
	}
	// She is asked first. Her AI doesn't exist yet, so a stand-in mood answers for her: usually yes,
	// sometimes not now, and a no is respected.
	Scene = std::make_unique<radici::character::IntimateScene>(radici::character::ContentLevel::Explicit);
	Scene->answer(radici::character::her_answer(radici::character::shortcut_mood(static_cast<uint64_t>(FPlatformTime::Cycles64()))));
	OutMessage = FText::GetEmpty();
	return true;
}

bool FRadiciCharacterEditorState::IsSceneOpen() const
{
	return Scene && Scene->phase() != radici::character::IntimateScene::Phase::Ended;
}

FText FRadiciCharacterEditorState::SceneText() const
{
	if (!Scene)
	{
		return FText::GetEmpty();
	}
	const radici::character::Preset* Elf = PresetFor("elf");
	const FString Her = Elf && !Elf->name.empty() ? Utf8ToString(Elf->name) : FString(TEXT("Saelith"));
	using Phase = radici::character::IntimateScene::Phase;
	using Ending = radici::character::IntimateScene::Ending;
	if (Scene->phase() == Phase::Playing)
	{
		return FText::FromString(FString::Printf(TEXT("%s said yes. The Explicit intimate scene plays here once it is built. Either of you can stop at any moment, and Skip always works."), *Her));
	}
	switch (Scene->ending())
	{
		case Ending::SheDeclined: return FText::FromString(FString::Printf(TEXT("%s says not now. Her answer is respected."), *Her));
		case Ending::SheStopped: return FText::FromString(FString::Printf(TEXT("%s stopped the scene."), *Her));
		case Ending::PlayerStopped: return FText::FromString(TEXT("You stopped the scene."));
		case Ending::Skipped: return FText::FromString(TEXT("Scene skipped."));
		case Ending::Finished: return FText::FromString(TEXT("The scene ended."));
		default: return FText::GetEmpty();
	}
}

void FRadiciCharacterEditorState::StopScene()
{
	if (Scene)
	{
		Scene->player_stops();
	}
}

void FRadiciCharacterEditorState::SkipScene()
{
	if (Scene)
	{
		Scene->skip();
	}
}

void FRadiciCharacterEditorState::MarkChanged(bool bContinuous)
{
	++Revision;
	bLastChangeContinuous = bContinuous;
	LastChangeTime = FPlatformTime::Seconds();
}
