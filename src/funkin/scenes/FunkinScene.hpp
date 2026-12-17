#pragma once

#include "peach/Scene.hpp"
#include "funkin/game/Conductor.hpp"

namespace funkin::scenes {
	class FunkinScene : public peach::Scene {
	public:
		FunkinScene();
		~FunkinScene() override;

		void update(float delta) override;

		static std::shared_ptr<game::Conductor> conductor;
	};
} // namespace peach::scenes
