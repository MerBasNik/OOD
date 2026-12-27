//
// Created by Вадим Патрушев on 27.12.2026.
//

#ifndef OOD_LIFE_LANDSCAPE_H
#define OOD_LIFE_LANDSCAPE_H

#include <SFML/Graphics/Image.hpp>

inline constexpr int SPRITE_SIZE = 20;
enum class SpriteRow
{
	Normal,
	Mutated,
	Poisoned
};
sf::Image CreateMeadow(sf::Vector2u size);
sf::Image CreateOrganismAtlas();

#endif
