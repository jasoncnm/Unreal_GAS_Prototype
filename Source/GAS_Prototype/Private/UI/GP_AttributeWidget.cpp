// Copyright Jason Mao


#include "UI/GP_AttributeWidget.h"

void UGP_AttributeWidget::OnAttributeChanged(const TTuple<FGameplayAttribute, FGameplayAttribute>& pair,
                                             UGP_AttributeSet* attributeSet)
{
	const float attributeValue = pair.Key.GetNumericValue(attributeSet);
	const float maxAttributeValue = pair.Value.GetNumericValue(attributeSet);
	BP_OnAttributeChange(attributeValue, maxAttributeValue);	
	
	
}

bool UGP_AttributeWidget::MatchesAttributes(const TTuple<FGameplayAttribute, FGameplayAttribute>& pair) const
{
	bool result = m_attribute == pair.Key && m_maxAttribute == pair.Value;
	return result;
}
