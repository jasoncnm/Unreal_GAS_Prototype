#include "GameplayTag/GPTags.h"

namespace GPTags
{
	namespace SetByCaller
	{
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Projectile, "GPTags.SetByCaller.Projectile",
		                               "Tag for magnitude set by caller for Projectile");
	}

	namespace GPAbilities
	{
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Primary, "GPTags.GPAbilities.Primary", "Tag for the Primary Ability");
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Secondary, "GPTags.GPAbilities.Secondary", "Tag for the Secondary Ability");
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Tertiary, "GPTags.GPAbilities.Tertiary", "Tag for the Tertiary Ability");
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(ActivateOnGiven,
		                               "GPTags.GPAbilities.ActivateOnGiven",
		                               "Tag for Abilities that should activate immediately once given");

		namespace Enemy
		{
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(Attack, "GPTags.GPAbilities.Enemy.Attack",
			                               "Tag for the Enemy Attack Ability");
		}
	}

	namespace Events
	{
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(KillScored, "GPTags.Events.KillScored", "Tag for the Enemy KillScored Event");

		namespace Enemy
		{
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(HitReact, "GPTags.Events.Enemy.HitReact",
			                               "Tag for the Enemy HitReact Event");
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(EndAttack, "GPTags.Events.Enemy.EndAttack",
			                               "Tag for the Enemy When ending attack");
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(MeleeTraceHit, "GPTags.Events.Enemy.MeleeTraceHit",
										   "Tag for the Enemy Melee Trace Hit");
		}

		namespace Player
		{
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(HitReact, "GPTags.Events.Player.HitReact",
			                               "Tag for the Player HitReact Event");
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(Death, "GPTags.Events.Player.Death",
			                               "Tag for the Player Death Event");
		}
		
	}
}
