#pragma once

#include "../game/Conductor.hpp"
#include "Scene.hpp"

namespace funkin::scenes {
	class FunkinScene : public peach::Scene {
	public:
		FunkinScene();
		~FunkinScene() override;

		void update(float delta) override;

		static std::shared_ptr<game::Conductor> conductor;
	};
} // namespace peach::scenes
