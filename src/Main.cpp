#include "peach/Game.hpp"
#include "funkin/scenes/TitleScene.hpp"
#include "peach/system/AudioDevice.hpp"
#include "peach/system/Window.hpp"

#ifdef __linux__
#include <iostream>
#include "gamemode_client.h"
#endif

using namespace peach;

int main() {

#if __linux__
	if (gamemode_request_start()) {
		std::cerr << "Failed to request gamemode start: " << gamemode_error_string() << std::endl;
	}
#endif

	constexpr int windowWidth = 1280;
	constexpr int windowHeight = 720;
	constexpr auto windowTitle = "Friday Night Funkin'";

	system::Window::open(windowWidth, windowHeight, windowTitle);
	system::AudioDevice::open();

	Game::start(std::make_unique<funkin::scenes::TitleScene>());

	Game::shutdown();
	system::AudioDevice::close();
	system::Window::close();

#if __linux__
	if (gamemode_request_end()) {
		std::cerr << "Failed to request gamemode end: " << gamemode_error_string() << std::endl;
	}
#endif

	return 0;
}
