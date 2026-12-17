#pragma once

#include "peach/Sprite.hpp"


namespace funkin::objects::notes {
	class StrumNote : public peach::Sprite {
		public:
			explicit StrumNote(uint8_t lane);
			~StrumNote() override;

			uint8_t lane = 0;
	};
}