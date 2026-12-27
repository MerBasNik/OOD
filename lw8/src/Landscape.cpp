//
// Created by Вадим Патрушев on 27.12.2026.
//

#include "Landscape.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <random>
#include <string_view>

static void Paint(sf::Image& image, unsigned x, unsigned y, std::initializer_list<std::string_view> rows)
{
	static const auto palette = [] {
		std::array<sf::Color, 256> colors{};
		colors['#'] = { 33, 43, 48 };
		colors['w'] = { 255, 252, 229 };
		colors['c'] = { 224, 216, 185 };
		colors['s'] = { 161, 159, 144 };
		colors['g'] = { 90, 104, 121 };
		colors['l'] = { 150, 168, 181 };
		colors['d'] = { 55, 68, 84 };
		colors['e'] = { 255, 180, 58 };
		colors['o'] = { 25, 68, 42 };
		colors['a'] = { 40, 105, 47 };
		colors['b'] = { 78, 153, 52 };
		colors['h'] = { 171, 211, 66 };
		return colors;
	}();
	for (auto row : rows)
	{
		unsigned column = x;
		for (unsigned char pixel : row)
		{
			if (pixel != '.')
			{
				image.setPixel({ column, y }, palette[pixel]);
			}
			++column;
		}
		++y;
	}
}

sf::Image CreateOrganismAtlas()
{
	sf::Image image({ 3 * SPRITE_SIZE, 3 * SPRITE_SIZE }, sf::Color::Transparent);
	// clang-format off
	// Куст
	Paint(image, 2, 3, {
		".......ooo......",
		"......ohhbo.....",
		"...oooohbao.ooo.",
		"..ohhbohao.ohhbo",
		"..obhbaoo.ohbbao",
		"...obaaooobaaoo.",
		".oooaoobboooo...",
		"ohhhboohbaohhbo.",
		"obhbbboobaoobao.",
		".oaaaoaooooaao..",
		"..oooobaoooo....",
		".....oao........",
		".....ooo........"
	});
	// Овца
	Paint(image, SPRITE_SIZE, 3, {
		".....###..###.......",
		"...##www##www##.....",
		"..#wwwwwwwwwwww#....",
		".#wwwwcwwwwwwcww#...",
		".#wwcwwwwcww###w###.",
		"##wwwwwwwww#ggd#dd#.",
		"#cwwwwwwwcww#ddddd#.",
		".#cwwcwwwwwc#ddwd#..",
		".#ccwwwwcwwc#dddd##.",
		"..#scccwccccs#ddd##.",
		"...##ss##ss##.####..",
		"...#d##..#d##.......",
		"...#d#...#d#........",
		"...###...###........"
	});
	// Волк
	Paint(image, 2 * SPRITE_SIZE, 2, {
		"............#...#...",
		"...........#d#.#d#..",
		"...........#gl#gg#..",
		"..........#lgllgg#..",
		"....######lgddlgd#..",
		"...#gllllgggddegl##.",
		"..#ggggggggddgllww##",
		".#gdggddggddgllwwc##",
		"#gdd#ddddddgllwc##..",
		"#dd##ggddllllwc#....",
		"###.#gg#cccc#g#.....",
		"...#gd#.####.dg#....",
		"...#d#......#dg#....",
		"..#lg#......#ll#....",
		"..####......####...."
	});
	// clang-format on
	// Во второй строке атласа сохраняем светотень спрайтов в фиолетовых тонах.
	for (unsigned y = 0; y < SPRITE_SIZE; ++y)
	{
		for (unsigned x = 0; x < image.getSize().x; ++x)
		{
			const auto pixel = image.getPixel({ x, y });
			if (!pixel.a)
			{
				continue;
			}
			const int light = (pixel.r + 2 * pixel.g + pixel.b) / 4;
			if (x >= 2 * SPRITE_SIZE)
			{
				auto pink = light < 50 ? sf::Color(75, 26, 56) : sf::Color(std::min(255, light + 140), std::min(225, light - 12), std::min(245, light + 65));
				image.setPixel({ x, y + 2 * SPRITE_SIZE }, pink);
			}
			image.setPixel({ x, y + SPRITE_SIZE }, sf::Color(std::min(255, light * 3 / 2), light * 3 / 4, std::min(255, light * 2 + 15)));
		}
	}
	Paint(image, 0, 2 * SPRITE_SIZE, { "..##..", "....##", "###...", "###...", "....##", "..##.." });
	return image;
}

sf::Image CreateMeadow(sf::Vector2u size)
{
	sf::Image image(size);
	std::mt19937 random(17);
	// Крупные пятна травы и мелкая фактура не зависят от генератора модели.
	for (unsigned y = 0; y < size.y; ++y)
	{
		for (unsigned x = 0; x < size.x; ++x)
		{
			double u = x / 75., v = y / 60.;
			int light = int(8 * std::sin(u + std::sin(2 * v)) + 6 * std::cos(v + u * .6) + 4 * std::sin(4 * u + v) * std::cos(3 * v)) + int(random() % 9) - 4;
			image.setPixel({ x, y }, sf::Color(132 + light, 165 + light, 89 + light / 2));
		}
	}
	for (unsigned i = 0; i < size.x * size.y / 140; ++i)
	{
		unsigned x = random() % (size.x - 8), y = random() % (size.y - 6);
		auto grass = random() % 2 ? sf::Color(105, 143, 72) : sf::Color(161, 187, 101);
		image.setPixel({ x, y }, grass);
		image.setPixel({ x + 1, y + 1 }, grass);
		image.setPixel({ x + 3, y }, grass);
		if (i % 57 == 0)
		{
			image.setPixel({ x + 1, y }, i % 2 ? sf::Color(253, 218, 101) : sf::Color(239, 236, 202));
			image.setPixel({ x + 4, y + 2 }, sf::Color(249, 231, 173));
		}
		if (i % 139 == 0)
		{
			Paint(image, x, y, { "..ccc...", ".cssss..", "sssssgg.", "ggggggg." });
		}
	}
	return image;
}
