#pragma once

#include <array>

#include "FunkinScene.hpp"
#include "peach/Sprite.hpp"

namespace funkin::scenes {
	class MainMenuScene : public FunkinScene {
	public:
		MainMenuScene();
		~MainMenuScene() override;

		std::shared_ptr<peach::Sprite> menuBG = nullptr;
		std::shared_ptr<Group<peach::Sprite>> menuButtons = nullptr;

		std::array<std::string, 3> menuItems = {"storymode", "freeplay", "options"};

		void changeSelection(int8_t change);
		void update(float delta) override;

	protected:
		void create() override;
		uint8_t curSelected = 0;
	};
} // namespace funkin::scenes
