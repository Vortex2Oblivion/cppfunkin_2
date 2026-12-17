#pragma once

#include <memory>

#include "peach/Sprite.hpp"
#include "StrumNote.hpp"
#include "raylib.h"


namespace funkin::objects::notes {
	class Note : public peach::Sprite {
	public:
		Note(float strumTime, uint8_t lane, float speed, bool sustainNote = false, float sustainLength = 0.0f);

		~Note() override;

		float speed = 1.0f;
		float strumTime = 0.0f;
		float sustainLength = 0.0f;
		uint8_t lane = 0;
		bool sustainNote = false;
		bool wasHit = false;
		uint32_t stack = 1;

		static float pixelsPerMS;

		std::shared_ptr<StrumNote> clipStrum = nullptr;
		std::shared_ptr<Note> parentNote = nullptr;

		void updateY(float songPosition, float targetY);
		void setupSustain(const std::shared_ptr<Note> &parent, const std::shared_ptr<StrumNote> &strum);
		void draw(float x, float y, const std::shared_ptr<peach::Camera> &cam) override;

	protected:
		Rectangle tailSrc = {};
	};
} // namespace peach::objects::notes
