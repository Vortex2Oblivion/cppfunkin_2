#pragma once

#include "peach/Group.hpp"
#include "eventpp/callbacklist.h"

namespace funkin::objects {
	enum class CountdownTick : uint8_t {
		THREE,
		TWO,
		ONE,
		GO
	};
	class Countdown : public peach::Group<> {
	public:
		explicit Countdown(float beatLength, float x = 0.0f, float y = 0.0f);
		~Countdown() override;

		eventpp::CallbackList<void()> onFinish;
		eventpp::CallbackList<void(CountdownTick)> onTick;

		void start() const;

	protected:
		float beatLength;
		std::shared_ptr<peach::Sprite> readySprite = nullptr;
		std::shared_ptr<peach::Sprite> setSprite = nullptr;
		std::shared_ptr<peach::Sprite> goSprite = nullptr;
	};
} // namespace peach::objects
