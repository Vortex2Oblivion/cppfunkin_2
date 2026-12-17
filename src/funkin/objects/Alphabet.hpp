#pragma once

#include "peach/Group.hpp"
#include "peach/Sprite.hpp"

namespace funkin::objects {
	class AlphabetCharacter : public peach::Sprite {
	public:
		AlphabetCharacter(float x, float y, char character, bool bold = true);
		~AlphabetCharacter() override;

		bool bold = true;

		static std::unordered_map<char, std::string> characters;
		static std::unordered_map<char, std::string> boldCharacters;
	protected:
		char character;
	};

	class Alphabet : public peach::Group<AlphabetCharacter> {
	public:
		Alphabet(float x, float y, const std::string &text, bool bold = true);
		~Alphabet() override;

		bool bold = true;
		bool isMenuItem = false;

		int targetY = 0;

		Vector2 scale = Vector2One();
		Vector2 change = Vector2One();

		Vector2 distancePerItem = Vector2{.x = 20.0f, .y = 120.0f};
		Vector2 startPosition = Vector2Zero();

		std::string getText();
		[[nodiscard]] Vector2 getSize() const;

		void setText(const std::string &newText);

		void update(float delta) override;

	protected:
		std::string text;
	};

} // namespace peach::objects
