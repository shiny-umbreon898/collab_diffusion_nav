// Use to attach influence sources to actors such as objectives, player scent sources, or NPCs.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InfluenceSourceComponent.generated.h"

UCLASS(ClassGroup=(Diffusion), meta=(BlueprintSpawnableComponent))
class DIFFUSION_API UInfluenceSourceComponent
    : public UActorComponent
{
    GENERATED_BODY()

public:
    UInfluenceSourceComponent();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Diffusion|Influence")
    float InfluenceStrength = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Diffusion|Influence")
    float InfluenceRadius = 500.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Diffusion|Influence")
    bool bEnabled = true;


protected:

    virtual void BeginPlay() override;

public:

    virtual void TickComponent(
        float DeltaTime,
        ELevelTick TickType,
        FActorComponentTickFunction* ThisTickFunction
    ) override;
    
};
