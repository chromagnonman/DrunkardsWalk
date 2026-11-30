#include "DrunkardsWalkGameMode.h"
#include "DrunkardsWalkCharacter.h"

ADrunkardsWalkGameMode::ADrunkardsWalkGameMode()
{
	DefaultPawnClass = ADrunkardsWalkCharacter::StaticClass();
}
