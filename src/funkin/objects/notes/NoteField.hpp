#pragma once

#include "peach/Group.hpp"
#include "NoteLane.hpp"
#include "funkin/data/Song.hpp"
#include "eventpp/callbacklist.h"

namespace funkin::objects::notes {
	class NoteField : public peach::Group<NoteLane> {
		friend class NoteLane;

	public:
		explicit NoteField(float x = 0.0f, float y = 0.0f, uint8_t keyCount = 4, float speed = 1.0f,
						   const std::vector<data::NoteData> &noteDatas = {}, const std::shared_ptr<game::Conductor> &conductor = nullptr);

		~NoteField() override;

		float health = 50.0f;
		float accuracy = 100.0f;
		uint32_t combo = 0;

		Vector2 scale = Vector2One();
		Vector2 skew = Vector2Zero();
		Vector2 origin = Vector2Zero();

		eventpp::CallbackList<void()> onDeath;

		[[nodiscard]] uint16_t getMisses() const;
		[[nodiscard]] int getScore() const;
		[[nodiscard]] bool getBotplay() const;

		[[nodiscard]] bool isDead() const;

		void setBotplay(bool value);

		void update(float delta) override;
	protected:
		bool dead = false;
		bool botplay = false;
		void calculateAccuracy();

		size_t interactedNotes = 0;
		float notesHit = 0;
	};
} // namespace peach::objects::notes
