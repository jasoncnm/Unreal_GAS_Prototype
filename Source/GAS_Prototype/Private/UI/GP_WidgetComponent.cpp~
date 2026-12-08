// Copyright Jason Mao


#include "UI/GP_WidgetComponent.h"

#include "AbilitySystem/GP_AbilitySystemComponent.h"
#include "AbilitySystem/GP_AttributeSet.h"
#include "Blueprint/WidgetTree.h"
#include "Characters/GP_BaseCharacter.h"
#include "UI/GP_AttributeWidget.h"

// Called when the game starts
void UGP_WidgetComponent::BeginPlay()
{
	Super::BeginPlay();
	InitAbilitySystemData();
	if (!IsASCInitialized())
	{
		m_character->OnASCInitilized.AddDynamic(this, &ThisClass::OnASCInitialized);
		return;
	}

	InitializeAttributeDelegate();
}

void UGP_WidgetComponent::InitializeAttributeDelegate()
{
	if (!m_attributeSet->bAttributeInitialized)
	{
		m_attributeSet->OnAttributeInitialized.AddDynamic(this, &ThisClass::BindToAttributeChanges);
	}
	else
	{
		BindToAttributeChanges();
	}
}

void UGP_WidgetComponent::InitAbilitySystemData()
{
	m_character = Cast<AGP_BaseCharacter>(GetOwner());
	m_abilitySystemComponent = Cast<UGP_AbilitySystemComponent>(m_character->GetAbilitySystemComponent());
	m_attributeSet = Cast<UGP_AttributeSet>(m_character->GetAttributeSet());
}

bool UGP_WidgetComponent::IsASCInitialized() const
{
	return m_abilitySystemComponent.IsValid() && m_attributeSet.IsValid();
}

void UGP_WidgetComponent::OnASCInitialized(UAbilitySystemComponent* ASC, UAttributeSet* AS)
{
	m_abilitySystemComponent = Cast<UGP_AbilitySystemComponent>(ASC);
	m_attributeSet = Cast<UGP_AttributeSet>(AS);

	if (!IsASCInitialized()) return;
	InitializeAttributeDelegate();
}

void UGP_WidgetComponent::BindToAttributeChanges()
{
	printf("BindToAttributeChanges\n");

	for (const TTuple<FGameplayAttribute, FGameplayAttribute>& pair : m_attributeMap)
	{
		BindWidgetToAttributeChanges(GetUserWidgetObject(), pair); // for checking the own widget object
		// Otherwise loop over all children on the owned set, and do the same for them
		GetUserWidgetObject()->WidgetTree->ForEachWidget([this, &pair](UWidget * childWidget)
		{
			BindWidgetToAttributeChanges(childWidget, pair);
		});
	}
}

void UGP_WidgetComponent::BindWidgetToAttributeChanges(UWidget* widgetObject,
                                                       const TTuple<FGameplayAttribute, FGameplayAttribute>& pair) const
{
	UGP_AttributeWidget* attributeWidget = Cast<UGP_AttributeWidget>(widgetObject); 
	if (!IsValid(attributeWidget)) return; // We only care about GP_AttributeWidget
	if (!attributeWidget->MatchesAttributes(pair)) return; // Only Subscribe for matching Attributes

	attributeWidget->OnAttributeChanged(pair, m_attributeSet.Get()); // for initial values
	m_abilitySystemComponent->GetGameplayAttributeValueChangeDelegate(pair.Key).AddLambda(
		[this, attributeWidget, &pair](const FOnAttributeChangeData& attributeChangeData)
		{
			attributeWidget->OnAttributeChanged(pair, m_attributeSet.Get()); // for change during the game
		});

}
