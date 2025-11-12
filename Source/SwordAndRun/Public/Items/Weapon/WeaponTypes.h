#pragma once

UENUM(BlueprintType)
enum class EWeaponType : uint8
{
	EWT_OneHandedWeapon UMETA(DisplayName = "One-Handed Weapon"),
	EWT_TwoHandedWeapon UMETA(DisplayName = "Two-Handed Weapon")
};