#include "MainMenuScene.hpp"

#include "FreeplayScene.hpp"
#include "peach/Game.hpp"
#include "PlayScene.hpp"
#include "peach/math/Vector4.hpp"
#include "peach/sound/SoundManager.hpp"

namespace funkin::scenes {
	MainMenuScene::MainMenuScene() = default;

	MainMenuScene::~MainMenuScene() = default;

	void MainMenuScene::create() {
		FunkinScene::create();

		auto menuShader = std::make_shared<peach::graphics::Shader>("assets/shaders/menuBG.fs");
		menuShader->setValue("lightColor", ColorNormalize({.r = 253, .g = 232, .b = 113, .a = 255}), SHADER_UNIFORM_VEC4);
		menuShader->setValue("darkColor", ColorNormalize({.r = 220, .g = 121, .b = 41, .a = 255}), SHADER_UNIFORM_VEC4);

		menuBG = std::make_shared<peach::Sprite>();
		menuBG->loadTexture("assets/images/menuBG.png");
		menuBG->scale = Vector2{.x = 1.1f, .y = 1.1f};
		menuBG->screenCenter();
		menuBG->scrollFactor.y = 0.17f;
		menuBG->shaders = {menuShader};
		add(menuBG);

		menuButtons = std::make_shared<Group<peach::Sprite>>();
		add(menuButtons);

		constexpr float spacing = 160.0f;
		const float top = (static_cast<float>(GetRenderHeight()) - spacing * (static_cast<float>(menuItems.size()) - 1.0f)) / 2.0f;

		for (size_t i = 0; i < menuItems.size(); i++) {
			std::string item = menuItems[i];
			const auto menuButton = std::make_shared<peach::Sprite>();
			menuButton->loadTexture("assets/images/mainmenu/" + item + ".png");
			menuButton->animation.loadSparrow("assets/images/mainmenu/" + item + ".xml");
			menuButton->animation.addByPrefix("idle", item + " idle", 24, true);
			menuButton->animation.addByPrefix("selected", item + " selected", 24, true);
			menuButton->animation.play("idle");
			menuButton->screenCenter(peach::math::Axes::X);
			menuButton->position.y = top + spacing * static_cast<float>(i);
			menuButton->scrollFactor.y = 0.4f;
			menuButton->ID = i;
			menuButtons->add(menuButton);
		}

		changeSelection(0);
	}

	void MainMenuScene::update(const float delta) {
		FunkinScene::update(delta);
		if (IsKeyPressed(KEY_UP)) {
			changeSelection(-1);
		} else if (IsKeyPressed(KEY_DOWN)) {
			changeSelection(1);
		} else if (IsKeyPressed(KEY_ENTER)) {
			peach::Game::switchScene(std::make_unique<FreeplayScene>());
		}
		peach::Game::defaultCamera->target =
				Vector2Lerp(peach::Game::defaultCamera->target, menuButtons->members[curSelected]->getMidpoint(),
							1.0f - powf(1.0f - 0.06f, delta * 60.0f));
	}

	void MainMenuScene::changeSelection(const int8_t change) {
		curSelected = static_cast<uint8_t>(Wrap(static_cast<float>(curSelected + change), 0, static_cast<float>(menuItems.size())));
		for (size_t i = 0; i < menuItems.size(); i++) {
			const auto menuButton = menuButtons->members[i];
			menuButton->animation.play((i == static_cast<size_t>(curSelected)) ? "selected" : "idle", true);
			menuButton->updateHitbox();
			menuButton->screenCenter(peach::math::Axes::X);
		}
		if (change != 0) {
			peach::sound::SoundManager::playSound("assets/sounds/scrollMenu.ogg");
		}
	}
} // namespace funkin::scenes
