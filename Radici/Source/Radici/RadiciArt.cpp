#include "RadiciArt.h"

#include "Radici.h"

#include "Engine/SkeletalMesh.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"
#include "Sound/SoundBase.h"

namespace
{
	template <typename AssetType>
	AssetType* Find(const TCHAR* Folder, const FString& Name)
	{
		const FString Path = FString::Printf(TEXT("/Game/Era1/%s/%s.%s"), Folder, *Name, *Name);
		static TSet<FString> Missing;
		if (Missing.Contains(Path))
		{
			return nullptr;
		}
		AssetType* Found = LoadObject<AssetType>(nullptr, *Path, nullptr, LOAD_NoWarn | LOAD_Quiet);
		if (!Found)
		{
			Missing.Add(Path);
			UE_LOG(LogRadici, Error, TEXT("Art: %s is missing"), *Path);
		}
		return Found;
	}
}

UStaticMesh* RadiciArt::Model(const FString& Name)
{
	return Find<UStaticMesh>(TEXT("Models"), Name);
}

USkeletalMesh* RadiciArt::Creature(const FString& Name)
{
	return Find<USkeletalMesh>(TEXT("Creatures"), Name);
}

UMaterialInterface* RadiciArt::Material(const FString& Name)
{
	return Find<UMaterialInterface>(TEXT("Materials"), Name);
}

USoundBase* RadiciArt::Sound(const FString& Name)
{
	return Find<USoundBase>(TEXT("Sounds"), Name);
}
