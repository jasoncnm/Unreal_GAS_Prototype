// Copyright Jason Mao


#include "Tasks/GP_AttributeChangeTask.h"
#include "AbilitySystemComponent.h"

UGP_AttributeChangeTask* UGP_AttributeChangeTask::ListenForAttributeChange(
	UAbilitySystemComponent* abilitySystemComponent, FGameplayAttribute attribute)
{
	UGP_AttributeChangeTask* waitForAttributeChangeTask = NewObject<UGP_AttributeChangeTask>();
	waitForAttributeChangeTask->m_asc = abilitySystemComponent;
	waitForAttributeChangeTask->m_attributeToListenFor = attribute;

	if (!IsValid(abilitySystemComponent))
	{
		waitForAttributeChangeTask->RemoveFromRoot();
		return nullptr;
	}
	
	abilitySystemComponent->GetGameplayAttributeValueChangeDelegate(attribute)
	                      .AddUObject(waitForAttributeChangeTask, &UGP_AttributeChangeTask::AttributeChanged);
	
	return waitForAttributeChangeTask;
}

void UGP_AttributeChangeTask::EndTask()
{
	if (m_asc.IsValid())
	{
		m_asc->GetGameplayAttributeValueChangeDelegate(m_attributeToListenFor).RemoveAll(this);
	}
	
	SetReadyToDestroy();
	MarkAsGarbage();
}

void UGP_AttributeChangeTask::AttributeChanged(const FOnAttributeChangeData& data)
{
	m_onAttributeChanged.Broadcast(data.Attribute, data.NewValue, data.OldValue);
}
