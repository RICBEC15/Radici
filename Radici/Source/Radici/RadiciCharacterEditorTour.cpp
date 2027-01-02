#include "RadiciCharacterEditorTour.h"

#include "Radici.h"
#include "RadiciCharacterEditorState.h"
#include "RadiciCharacterStage.h"

#include "Framework/Application/SlateApplication.h"
#include "HAL/FileManager.h"
#include "HAL/PlatformMisc.h"
#include "HAL/PlatformTime.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "Misc/Paths.h"
#include "ShaderCompiler.h"
#include "UnrealClient.h"
#include "Widgets/SWidget.h"
#include "Widgets/Text/STextBlock.h"

namespace
{
	const FName ButtonKind(TEXT("SButton")), SliderKind(TEXT("SSlider")), BoxKind(TEXT("SEditableTextBox")), TextKind(TEXT("STextBlock"));

	// Visits what can be seen, in the order it is laid out, until Visit says stop.
	bool Walk(const TSharedRef<SWidget>& Widget, TFunctionRef<bool(const TSharedRef<SWidget>&)> Visit)
	{
		if (!Widget->GetVisibility().IsVisible())
		{
			return true;
		}
		if (!Visit(Widget))
		{
			return false;
		}
		FChildren* Children = Widget->GetChildren();
		for (int32 Index = 0; Children && Index < Children->Num(); ++Index)
		{
			if (!Walk(Children->GetChildAt(Index), Visit))
			{
				return false;
			}
		}
		return true;
	}

	bool Says(const TSharedRef<SWidget>& Widget, const FString& Label)
	{
		return Widget->GetType() == TextKind && StaticCastSharedRef<STextBlock>(Widget)->GetText().ToString() == Label;
	}

	FVector2D PlaceOf(const SWidget& Widget, double Across = 0.5)
	{
		return FVector2D(Widget.GetTickSpaceGeometry().GetAbsolutePositionAtCoordinates(FVector2D(Across, 0.5)));
	}
}

bool FRadiciCharacterEditorTour::IsWanted()
{
	FString Parts;
	return FParse::Param(FCommandLine::Get(), TEXT("RadiciTour")) || FParse::Value(FCommandLine::Get(), TEXT("RadiciTour="), Parts, false);
}

FRadiciCharacterEditorTour::FRadiciCharacterEditorTour(TSharedRef<FRadiciCharacterEditorState> InState, ARadiciCharacterStage& InStage, TSharedRef<SWidget> InScreen)
	: State(InState), Stage(&InStage), Screen(InScreen)
{
	FParse::Value(FCommandLine::Get(), TEXT("RadiciShots="), ShotFolder);
	FString List;
	FParse::Value(FCommandLine::Get(), TEXT("RadiciTour="), List, false);
	TArray<FString> Parts;
	List.ParseIntoArray(Parts, TEXT(","));
	// A mouse of its own: the real one stays where it is, and the check works in a window that nobody looks at too.
	FSlateApplication::Get().UsePlatformCursorForCursorUser(false);
	Rest();
	if (Parts.IsEmpty() || Parts.Contains(TEXT("speed")))
	{
		Watch(TEXT("whole body"), 4.0);
		Press(TEXT("Face"));
		Watch(TEXT("face"), 4.0);
		Press(TEXT("Whole body"));
	}
	for (int32 Who = 0; Who < State->NumCharacters(); ++Who)
	{
		const radici::character::CharacterDef& Character = State->Table().characters[static_cast<size_t>(Who)];
		const FString Id(UTF8_TO_TCHAR(Character.id.c_str()));
		const bool bAll = Parts.IsEmpty() || Parts.Contains(Id), bEach = Parts.Contains(TEXT("each-") + Id);
		if (!bAll && !bEach)
		{
			continue;
		}
		Press(FString(UTF8_TO_TCHAR(Character.label.c_str())));
		Expect(Id + TEXT(" on the stage"), [this, Who]() { return State->GetCharacterIndex() == Who; });
		if (bAll)
		{
			Portraits(Id + TEXT("-start"));
			Moving(Id + TEXT("-moving"));
			AllSliders(0.0f);
			Portraits(Id + TEXT("-lowest"));
			AllSliders(1.0f);
			Portraits(Id + TEXT("-highest"));
		}
		if (bEach)
		{
			EachSlider(Id);
		}
		Press(TEXT("Reset"));
	}
	if (Parts.IsEmpty() || Parts.Contains(TEXT("buttons")))
	{
		Buttons();
	}
	Finish();
}

FRadiciCharacterEditorTour::~FRadiciCharacterEditorTour()
{
	if (FSlateApplication::IsInitialized())
	{
		FSlateApplication::Get().UsePlatformCursorForCursorUser(true);
	}
}

void FRadiciCharacterEditorTour::Tick(float DeltaSeconds)
{
	Frame = DeltaSeconds;
	Waited += DeltaSeconds;
	++Frames;
	if (Done < Steps.Num() && Steps[Done]())
	{
		++Done;
		Waited = 0.0;
		Frames = 0;
	}
}

// ---------------------------------------------------------------------------
// The script
// ---------------------------------------------------------------------------
void FRadiciCharacterEditorTour::Portraits(const FString& Name)
{
	Press(TEXT("Whole body"));
	TurnTo(-18.0f);
	Shot(Name + TEXT("-body"));
	TurnTo(162.0f);
	Shot(Name + TEXT("-back"));
	Press(TEXT("Face"));
	TurnTo(-18.0f);
	Shot(Name + TEXT("-face"));
	TurnTo(-82.0f);
	Shot(Name + TEXT("-side"));
	TurnTo(-18.0f);
	Press(TEXT("Whole body"));
}

// What the player sees while the mouse is on a slider: the quick draft, not the finished figure.
void FRadiciCharacterEditorTour::Moving(const FString& Name)
{
	Drag(TEXT("Muscle mass"), 0.3, 0.95, 1.5, Name + TEXT("-body"));
	Press(TEXT("Face"));
	Steps.Add([this]() { return Waited > 1.0; });  // the camera gets there
	Drag(TEXT("Muscle mass"), 0.95, 0.3, 1.5, Name + TEXT("-face"));
	Press(TEXT("Whole body"));
}

// Every slider alone at both ends, the others where they start.
void FRadiciCharacterEditorTour::EachSlider(const FString& Who)
{
	for (const radici::character::SliderDef& Slider : State->Table().sliders)
	{
		if (Slider.hidden)
		{
			continue;
		}
		const FString Id(UTF8_TO_TCHAR(Slider.id.c_str()));
		const bool bFace = Slider.group != "overall" && Slider.group != "torso" && Slider.group != "limbs";
		for (const float Where : {0.0f, 1.0f})
		{
			Press(TEXT("Reset"));
			OneSlider(Id, Where);
			Press(bFace ? TEXT("Face") : TEXT("Whole body"));
			Shot(Who + TEXT("-") + Id + (Where > 0.5f ? TEXT("-high") : TEXT("-low")));
		}
	}
	Press(TEXT("Whole body"));
}

void FRadiciCharacterEditorTour::Buttons()
{
	const FString Name(TEXT("Tour"));
	const auto Values = [this]() { return State->CurrentPreset().values; };
	const auto Start = radici::character::default_preset(State->Table(), State->Table().characters[0]).values;
	const TSharedRef<std::vector<float>> Kept = MakeShared<std::vector<float>>();

	Press(FString(UTF8_TO_TCHAR(State->Table().characters[0].label.c_str())));
	Press(TEXT("Reset"));
	Expect(TEXT("Reset"), [Values, Start]() { return Values() == Start; });
	Expect(TEXT("reading every button"), [this]() { return LabelsFit(); });
	Type(TEXT("Name"), Name);
	Expect(TEXT("Name"), [this, Name]() { return State->GetName() == Name; });
	Drag(TEXT("Height"), 0.25, 0.9, 2.0);
	Expect(TEXT("a slider dragged with the mouse"), [this, Values, Start]() { return Values() != Start && FMath::IsNearlyEqual(State->GetNormalized(1), 0.9f, 0.03f); });
	Shot(TEXT("dragged"));
	Press(TEXT("Randomize"));
	Expect(TEXT("Randomize"), [Values, Start]() { return Values() != Start; });
	Shot(TEXT("random"));
	Do([Values, Kept]() { *Kept = Values(); });
	Press(TEXT("Save"));
	Expect(TEXT("Save"), [this]() { return IFileManager::Get().FileExists(*State->SavePath()); });
	Press(TEXT("Reset"));
	Press(TEXT("Load"));
	Expect(TEXT("Load"), [this, Values, Kept, Name]()
	{
		double Worst = 0.0;
		for (size_t Index = 0; Index < Kept->size(); ++Index)
		{
			Worst = FMath::Max(Worst, FMath::Abs(static_cast<double>(Values()[Index]) - (*Kept)[Index]));
		}
		return Worst < 0.01 && State->GetName() == Name;
	});
	Press(TEXT("Face"));
	Expect(TEXT("Face"), [this]() { return State->GetZoom() == 1.0f; });
	Shot(TEXT("loaded-face"));
	Press(TEXT("Whole body"));
	Expect(TEXT("Whole body"), [this]() { return State->GetZoom() == 0.0f; });

	// The mouse on the stage: a drag turns, the wheel zooms.
	const TSharedRef<FVector2D> Before = MakeShared<FVector2D>();
	Do([this, Before]()
	{
		*Before = FVector2D(State->GetModelYaw(), State->GetZoom());
		const FGeometry& Area = Screen->GetTickSpaceGeometry();
		Mouse(FVector2D(Area.GetAbsolutePositionAtCoordinates(FVector2D(0.55, 0.45))), false);
	});
	Do([this]() { Mouse(Cursor, true); });
	Do([this]() { Mouse(Cursor + FVector2D(90.0, 0.0), true); });
	Do([this]() { Mouse(Cursor, false); });
	Do([this]()
	{
		FSlateApplication& Slate = FSlateApplication::Get();
		Slate.ProcessMouseWheelOrGestureEvent(FPointerEvent(FSlateApplicationBase::CursorUserIndex, FSlateApplicationBase::CursorPointerIndex, Cursor, Cursor, TSet<FKey>(), EKeys::Invalid, 2.0f, FModifierKeysState()), nullptr);
	});
	Expect(TEXT("turning and zooming with the mouse"), [this, Before]() { return !FMath::IsNearlyEqual(Before->X, static_cast<double>(State->GetModelYaw()), 5.0) && State->GetZoom() > Before->Y; });
	Press(TEXT("Whole body"));
	TurnTo(-18.0f);

	Press(TEXT("Start story"));
	Expect(TEXT("Start story"), [this]() { return State->IsStoryStarted(); });
	Shot(TEXT("story"));
	Expect(TEXT("reading every button on the card"), [this]() { return LabelsFit(); });
	Press(TEXT("Back to the editor"));
	Expect(TEXT("Back to the editor"), [this]() { return !State->IsStoryStarted(); });
}

void FRadiciCharacterEditorTour::Finish()
{
	Press(TEXT("Start story"));
	const bool bGoesOn = FParse::Param(FCommandLine::Get(), TEXT("RadiciAutoplay"));
	Do([this, bGoesOn]()
	{
		UE_LOG(LogRadici, Display, TEXT("Tour finished: %d checks, %d failed%s"), Checks, Failures, bGoesOn ? TEXT("; now Play") : TEXT(""));
		if (!bGoesOn)
		{
			FPlatformMisc::RequestExit(false);
		}
	});
	if (bGoesOn)
	{
		Press(TEXT("Play"));
	}
}

// ---------------------------------------------------------------------------
// Steps
// ---------------------------------------------------------------------------
void FRadiciCharacterEditorTour::Do(TFunction<void()> Action)
{
	Steps.Add([Action]()
	{
		Action();
		return true;
	});
}

void FRadiciCharacterEditorTour::Expect(const FString& What, TFunction<bool()> Check)
{
	Do([this, What, Check]() { Note(Check(), What); });
}

void FRadiciCharacterEditorTour::Note(bool bGood, const FString& What)
{
	++Checks;
	if (bGood)
	{
		UE_LOG(LogRadici, Display, TEXT("Tour: %s works"), *What);
	}
	else
	{
		++Failures;
		UE_LOG(LogRadici, Error, TEXT("Tour: %s FAILED"), *What);
	}
}

void FRadiciCharacterEditorTour::Press(const FString& Label)
{
	// The layout settles for a moment first: what was pressed before may have moved things.
	Steps.Add([this]() { return Waited > 0.1; });
	Do([this, Label]()
	{
		const TSharedPtr<SWidget> Button = Find(ButtonKind, Label);
		if (!Button.IsValid())
		{
			Note(false, FString::Printf(TEXT("finding the button \"%s\""), *Label));
			return;
		}
		Mouse(PlaceOf(*Button), false);
		Mouse(Cursor, true);
	});
	Do([this]() { Mouse(Cursor, false); });
	Steps.Add([this]() { return Waited > 0.05; });
}

void FRadiciCharacterEditorTour::Type(const FString& Label, const FString& Text)
{
	Do([this, Label, Text]()
	{
		const TSharedPtr<SWidget> Box = Find(BoxKind, Label);
		if (!Box.IsValid())
		{
			Note(false, FString::Printf(TEXT("finding the box \"%s\""), *Label));
			return;
		}
		Mouse(PlaceOf(*Box), false);
		Mouse(Cursor, true);
	});
	Do([this, Text]()
	{
		Mouse(Cursor, false);
		FSlateApplication& Slate = FSlateApplication::Get();
		Slate.ProcessKeyDownEvent(FKeyEvent(EKeys::A, FModifierKeysState(false, false, true, false, false, false, false, false, false), FSlateApplicationBase::CursorUserIndex, false, 'A', 'A'));
		for (const TCHAR Letter : Text)
		{
			Slate.ProcessKeyCharEvent(FCharacterEvent(Letter, FModifierKeysState(), FSlateApplicationBase::CursorUserIndex, false));
		}
	});
}

void FRadiciCharacterEditorTour::Watch(const FString& What, double Seconds)
{
	Rest();
	Steps.Add([this]() { return Waited > 8.0; });  // the picture needs a while to find the quality this computer can draw
	const TSharedRef<double> Longest = MakeShared<double>(0.0);
	Steps.Add([this, What, Seconds, Longest]()
	{
		*Longest = FMath::Max(*Longest, Frame);
		if (Waited < Seconds)
		{
			return false;
		}
		UE_LOG(LogRadici, Display, TEXT("Tour: %s, untouched for %.1f s: %.0f frames a second, the longest %.0f ms"), *What, Waited, Frames / Waited, *Longest * 1000.0);
		return true;
	});
}

void FRadiciCharacterEditorTour::Drag(const FString& Slider, double From, double To, double Seconds, const FString& Picture)
{
	struct FRun
	{
		TSharedPtr<SWidget> Widget;
		int32 Frames = 0, Followed = 0;
		double Longest = 0.0;
		bool bTaken = false;
	};
	const TSharedRef<FRun> Run = MakeShared<FRun>();
	Do([this, Run, Slider, From]()
	{
		Run->Widget = Find(SliderKind, Slider);
		if (!Run->Widget.IsValid())
		{
			Note(false, FString::Printf(TEXT("finding the slider \"%s\""), *Slider));
			return;
		}
		Mouse(PlaceOf(*Run->Widget, From), false);
		Mouse(Cursor, true);
		Run->Followed = Stage.IsValid() ? Stage->GetBuilds() : 0;
	});
	Steps.Add([this, Run, Slider, From, To, Seconds, Picture]()
	{
		if (!Run->Widget.IsValid())
		{
			return true;
		}
		++Run->Frames;
		Run->Longest = FMath::Max(Run->Longest, Frame);
		Mouse(PlaceOf(*Run->Widget, FMath::Lerp(From, To, FMath::Min(Waited / Seconds, 1.0))), true);
		const int32 Followed = Stage.IsValid() ? Stage->GetBuilds() - Run->Followed : 0;
		if (!Picture.IsEmpty() && !Run->bTaken && Waited > 0.6 * Seconds && Followed > 1)
		{
			Run->bTaken = true;
			TakePicture(Picture);
		}
		if (Waited < Seconds || FScreenshotRequest::IsScreenshotRequested())
		{
			return false;
		}
		Mouse(Cursor, false);
		if (Picture.IsEmpty())
		{
			UE_LOG(LogRadici, Display, TEXT("Tour: dragging %s for %.1f s: %.0f frames a second, the longest %.0f ms; the figure followed %d times"), *Slider, Waited, Run->Frames / Waited, Run->Longest * 1000.0, Followed);
		}
		else if (!Run->bTaken)
		{
			Note(false, TEXT("following the slider for the picture ") + Picture);
		}
		Run->Widget.Reset();
		return true;
	});
}

void FRadiciCharacterEditorTour::TurnTo(float Yaw)
{
	Do([this, Yaw]() { State->Turn(FMath::FindDeltaAngleDegrees(Yaw, State->GetModelYaw()) / 0.4f, 0.0f); });
}

void FRadiciCharacterEditorTour::AllSliders(float Where)
{
	Do([this, Where]()
	{
		for (int32 Slider = 0; Slider < State->NumSliders(); ++Slider)
		{
			State->SetNormalized(Slider, Where);  // the hidden ones are refused
		}
	});
}

void FRadiciCharacterEditorTour::OneSlider(const FString& Id, float Where)
{
	Do([this, Id, Where]() { State->SetNormalized(State->Table().slider_index(TCHAR_TO_UTF8(*Id)), Where); });
}

// Until the finished figure is on the stage, the camera has stopped and the materials are ready. Light and smooth
// edges are gathered over some frames: on a slow PC a second is too short for them.
void FRadiciCharacterEditorTour::Rest()
{
	Steps.Add([this]()
	{
		const bool bBusy = !Stage.IsValid() || !Stage->IsAtRest() || (GShaderCompilingManager && GShaderCompilingManager->IsCompiling());
		if (bBusy)
		{
			Waited = 0.0;
			Frames = 0;
		}
		return Waited > 1.0 && Frames > 24;
	});
}

void FRadiciCharacterEditorTour::Shot(const FString& Name)
{
	if (ShotFolder.IsEmpty())
	{
		return;
	}
	Rest();
	Do([this, Name]() { TakePicture(Name); });
	Steps.Add([this]() { return Waited > 0.1 && !FScreenshotRequest::IsScreenshotRequested(); });
}

void FRadiciCharacterEditorTour::TakePicture(const FString& Name)
{
	if (!ShotFolder.IsEmpty())
	{
		FScreenshotRequest::RequestScreenshot(FPaths::Combine(ShotFolder, FString::Printf(TEXT("%03d-%s.png"), ++Shots, *Name)), true, false);
	}
}

// ---------------------------------------------------------------------------
// Hands
// ---------------------------------------------------------------------------
void FRadiciCharacterEditorTour::Mouse(const FVector2D& Place, bool bDown)
{
	FSlateApplication& Slate = FSlateApplication::Get();
	const TSet<FKey> Held = bHeld ? TSet<FKey>({EKeys::LeftMouseButton}) : TSet<FKey>();
	const auto Event = [&](const TSet<FKey>& Buttons, const FKey& Button)
	{
		return FPointerEvent(FSlateApplicationBase::CursorUserIndex, FSlateApplicationBase::CursorPointerIndex, Place, Cursor, Buttons, Button, 0.0f, FModifierKeysState());
	};
	Slate.SetCursorPos(Place);
	if (Place != Cursor)
	{
		Slate.ProcessMouseMoveEvent(Event(Held, EKeys::Invalid));
		Cursor = Place;
	}
	if (bDown != bHeld)
	{
		bHeld = bDown;
		if (bDown)
		{
			Slate.ProcessMouseButtonDownEvent(nullptr, Event({EKeys::LeftMouseButton}, EKeys::LeftMouseButton));
		}
		else
		{
			Slate.ProcessMouseButtonUpEvent(Event(TSet<FKey>(), EKeys::LeftMouseButton));
		}
	}
}

// A button by what is written on it; a slider or a box by what is written before it.
TSharedPtr<SWidget> FRadiciCharacterEditorTour::Find(const FName& Kind, const FString& Label) const
{
	TSharedPtr<SWidget> Found;
	bool bRead = false;
	Walk(Screen, [&](const TSharedRef<SWidget>& Widget)
	{
		if (Widget->GetType() == Kind)
		{
			if (Kind != ButtonKind)
			{
				Found = bRead ? Widget.ToSharedPtr() : Found;
			}
			else
			{
				Walk(Widget, [&](const TSharedRef<SWidget>& Inside)
				{
					Found = Says(Inside, Label) ? Widget.ToSharedPtr() : Found;
					return !Found.IsValid();
				});
			}
		}
		bRead = bRead || Says(Widget, Label);
		return !Found.IsValid();
	});
	return Found;
}

// A label gets no more room than its button has, and what is too long for it is cut.
bool FRadiciCharacterEditorTour::LabelsFit() const
{
	bool bAll = true;
	Walk(Screen, [&](const TSharedRef<SWidget>& Widget)
	{
		if (Widget->GetType() == ButtonKind)
		{
			Walk(Widget, [&](const TSharedRef<SWidget>& Inside)
			{
				if (Inside->GetType() == TextKind)
				{
					const double Needed = Inside->GetDesiredSize().X, Given = Inside->GetTickSpaceGeometry().GetLocalSize().X;
					if (Needed > Given + 0.5)
					{
						UE_LOG(LogRadici, Error, TEXT("Tour: \"%s\" is cut: it needs %.0f and has %.0f"), *StaticCastSharedRef<STextBlock>(Inside)->GetText().ToString(), Needed, Given);
						bAll = false;
					}
				}
				return true;
			});
		}
		return true;
	});
	return bAll;
}
