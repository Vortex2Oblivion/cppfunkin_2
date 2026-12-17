#pragma once

#include <memory>
#include <vector>

#include "peach/Group.hpp"
#include "Note.hpp"
#include "eventpp/callbacklist.h"
#include "funkin/data/Song.hpp"
#include "funkin/game/Conductor.hpp"
#include "raylib.h"

namespace funkin::objects::notes {
	class NoteField;
	class NoteLane : public peach::Group<> {
		friend class NoteField;

	public:
		NoteLane(float x, float y, const std::vector<data::NoteData> &noteDatas, uint8_t lane,
				 const std::shared_ptr<game::Conductor> &conductor, NoteField *parent = nullptr);
		~NoteLane() override;

		bool botplay = false;
		bool pressed = false;
		bool held = false;
		KeyboardKey bind = KEY_NULL;

		uint16_t lane = 0;

		float speed = 1.0f;
		float accuracy = 100.0f;
		uint16_t misses = 0;
		uint32_t combo = 0;

		float score = 0; // calculated as a float internally

		float minHealth = 0.0f;
		float maxHealth = 100.0f;
		float health = Lerp(minHealth, maxHealth, 0.5);
		float healthMissPenalty = 4.0f;

		float minHitTime = 180.0f;
		float maxHitTime = 180.0f;

		float spawnTime = 2000.0f;

		float maxScore = 500;
		float holdScore = 250.0f;
		float holdHealthMultiplier = 0.06f;
		float scoreMissPenalty = 10;

		std::shared_ptr<Group<Note>> sustains;
		std::shared_ptr<Group<Note>> notes;
		std::shared_ptr<StrumNote> strum;
		std::vector<std::shared_ptr<Note>> toInvalidate = {};

		eventpp::CallbackList<void(std::shared_ptr<Note>)> onNoteHit;
		eventpp::CallbackList<void(std::shared_ptr<Note>)> onNoteMiss;

		void update(float delta) override;

	protected:
		uint16_t noteDataIndex = 0;
		std::vector<data::NoteData> noteDatas;
		size_t interactedNotes = 0;
		float notesHit = 0;

		std::shared_ptr<game::Conductor> conductor = nullptr;
		NoteField *parent = nullptr;

		void calculateAccuracy();
	};
} // namespace funkin::objects::notes
