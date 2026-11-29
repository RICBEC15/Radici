#pragma once

#include "CoreMinimal.h"

#include "radici/character/body.hpp"
#include "radici/character/params.hpp"

#include <vector>

/**
 * What the character editor edits: the slider table from data/character/params.json, one preset per
 * character (the Immortal and Saelith), and how the stage is viewed. The editor panel writes it and
 * the stage reads it to rebuild the body. Game thread only.
 */
class FRadiciCharacterEditorState
{
public:
	// Reads the slider table. On failure the editor shows OutError instead of the sliders.
	bool Load(FString& OutError);
	bool IsLoaded() const { return bLoaded; }

	const radici::character::ParamTable& Table() const { return Params; }
	int32 NumCharacters() const;
	int32 NumSliders() const;
	int32 GetCharacterIndex() const { return CharacterIndex; }
	void SetCharacterIndex(int32 NewIndex);
	const radici::character::CharacterDef& Character() const;
	const radici::character::Preset& CurrentPreset() const;

	bool IsSliderUsed(int32 Slider) const;
	bool IsGroupUsed(int32 Group) const;
	float GetValue(int32 Slider) const;
	// A slider runs from 0 to 1 across the character's own range, which already holds the adult-only
	// limits, so no position of any slider gives a child-like body.
	float GetNormalized(int32 Slider) const;
	void SetNormalized(int32 Slider, float Normalized);
	FText FormatValue(int32 Slider) const;

	FString GetName() const;
	void SetName(const FString& NewName);
	bool IsFromPhoto() const;

	void Randomize();
	void ResetToDefaults();
	bool Save(FText& OutMessage) const;
	bool LoadSaved(FText& OutMessage);
	FString SavePath() const;

	// "Adult proportions: ..." from the same check the core's tests run on every range corner.
	FText ProportionText() const;

	// What the stage watches. A continuous change (a slider being dragged) gets quick draft meshes
	// until it settles; any other change gets the fine mesh at once.
	uint32 GetRevision() const { return Revision; }
	double GetLastChangeTime() const { return LastChangeTime; }
	bool WasLastChangeContinuous() const { return bLastChangeContinuous; }

	// View controls. Dragging turns the body and tilts the camera; zoom 0 frames the whole body and
	// 1 the face.
	void Turn(float DeltaX, float DeltaY);
	void AddZoom(float Steps);
	void SetZoom(float NewZoom);
	float GetZoom() const { return Zoom; }
	float GetModelYaw() const { return ModelYaw; }
	float GetCameraPitch() const { return CameraPitch; }
	// How much of the screen width the panel covers, so the stage can center the body in the rest.
	void SetPanelFraction(float Fraction) { PanelFraction = Fraction; }
	float GetPanelFraction() const { return PanelFraction; }

	static FString ParamsPath();

private:
	radici::character::Preset& EditedPreset();
	void MarkChanged(bool bContinuous);

	radici::character::ParamTable Params;
	std::vector<radici::character::Preset> Presets;  // one per character, in table order
	int32 CharacterIndex = 0;
	bool bLoaded = false;

	uint32 Revision = 0;
	double LastChangeTime = 0.0;
	bool bLastChangeContinuous = false;

	float ModelYaw = -18.0f;
	float CameraPitch = -4.0f;
	float Zoom = 0.0f;
	float PanelFraction = 0.0f;

	mutable uint32 ProportionRevision = 0xFFFFFFFFu;
	mutable FText CachedProportionText;
};
