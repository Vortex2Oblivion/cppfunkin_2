#pragma once

#include "peach/Sprite.hpp"

namespace funkin::objects {
	class HealthIcon : public peach::Sprite {
	public:
		HealthIcon(float x, float y, const std::string &character);
		~HealthIcon() override;
	};
} // namespace peach::objects
