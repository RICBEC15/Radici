#include "RadiciFigure.h"

#include "RadiciArt.h"

#include "Engine/SkeletalMesh.h"

bool URadiciFigure::Become(const FString& Creature, bool bAnimal)
{
	USkeletalMesh* Model = RadiciArt::Creature(Creature);
	if (!Model)
	{
		return false;
	}
	SetSkinnedAssetAndUpdate(Model);
	const FReferenceSkeleton& Skeleton = Model->GetRefSkeleton();
	RestPose = Skeleton.GetRefBonePose();
	Limbs.Init(INDEX_NONE, RestPose.Num());
	for (int32 Bone = 1; Bone < RestPose.Num(); ++Bone)
	{
		RestPose[Bone] = RestPose[Bone] * RestPose[Skeleton.GetParentIndex(Bone)];
	}
	FVector Joints[RadiciBoneCount];
	for (int32 Limb = 0; Limb < RadiciBoneCount; ++Limb)
	{
		const int32 Bone = Skeleton.FindBoneIndex(FName(RadiciBoneName(Limb)));
		// People have no jaw or tail of their own: those follow the bone they hang from.
		Joints[Limb] = Bone != INDEX_NONE ? RestPose[Bone].GetLocation() : Limb == 0 ? FVector::ZeroVector : Joints[RadiciBoneParent(Limb)];
		if (Bone != INDEX_NONE)
		{
			Limbs[Bone] = Limb;
		}
	}
	const FBoxSphereBounds Box = Model->GetBounds();
	Puppet.SetRest(Joints, Box.Origin.Z + Box.BoxExtent.Z, bAnimal);
	return true;
}

void URadiciFigure::Live(float DeltaSeconds)
{
	Puppet.Update(DeltaSeconds);
	const USkinnedAsset* Model = GetSkinnedAsset();
	if (!Model || BoneSpaceTransforms.Num() != RestPose.Num())
	{
		return;
	}
	const FReferenceSkeleton& Skeleton = Model->GetRefSkeleton();
	TArray<FTransform, TInlineAllocator<32>> Posed;
	Posed.SetNum(RestPose.Num());
	for (int32 Bone = 0; Bone < RestPose.Num(); ++Bone)
	{
		const int32 Parent = Skeleton.GetParentIndex(Bone);
		if (Limbs[Bone] != INDEX_NONE)
		{
			Posed[Bone] = RestPose[Bone] * Puppet.Move(Limbs[Bone]);
		}
		else
		{
			Posed[Bone] = Parent == INDEX_NONE ? RestPose[Bone] : RestPose[Bone].GetRelativeTransform(RestPose[Parent]) * Posed[Parent];
		}
		BoneSpaceTransforms[Bone] = Parent == INDEX_NONE ? Posed[Bone] : Posed[Bone].GetRelativeTransform(Posed[Parent]);
	}
	RefreshBoneTransforms();
}

FVector URadiciFigure::Palm(int32 Side) const
{
	const ERadiciBone Hand = Side ? ERadiciBone::HandR : ERadiciBone::HandL, Fore = Side ? ERadiciBone::ForearmR : ERadiciBone::ForearmL;
	const FVector Wrist = Puppet.RestJoint(Hand);
	return Puppet.Move(Hand).TransformPosition(Wrist + (Wrist - Puppet.RestJoint(Fore)).GetSafeNormal() * Puppet.GetHeight() * 0.045);
}
