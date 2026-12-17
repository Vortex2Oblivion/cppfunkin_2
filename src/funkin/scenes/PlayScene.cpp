#include "PlayScene.hpp"

#include <iostream>

#include "MainMenuScene.hpp"
#include "funkin/game/events/CameraTarget.hpp"
#include "funkin/objects/HealthBar.hpp"
#include "peach/Game.hpp"
#include "peach/Text.hpp"
#include "peach/sound/SoundManager.hpp"
#include "peach/utilities/Tween.hpp"

namespace funkin::scenes {

	using namespace game;
	data::SongData PlayScene::songData = {};
	std::string PlayScene::songName;

	PlayScene::PlayScene() = default;

	PlayScene::~PlayScene() {
		scripts.clear();
		events.clear();
	};

	void PlayScene::create() {
		Scene::create();

		for (const auto &file: std::filesystem::directory_iterator("assets/songs/" + songName)) {
			auto fileString = file.path().string();
			if (fileString.ends_with(".pluto")) {
				scripts.push_back(std::make_shared<modding::PlutoScript>(fileString));
			}
		}

		camHUD = std::make_shared<peach::Camera>();
		peach::Game::cameras.push_back(camHUD);

		setOnScripts("camHUD", camHUD);

		events = songData.events;

		inst = data::Song::getInst(songName, songData.instrumental);
		voicesPlayer = data::Song::getPlayerVoices(songName, songData.player, songData.instrumental);
		voices = data::Song::getOpponentVoices(songName, songData.opponent, songData.instrumental);

		tracks = {inst, voicesPlayer, voices};

		conductor = std::make_shared<Conductor>(tracks);
		conductor->changeBPM(songData.bpm);
		conductor->time = -conductor->crochet * 5.0f;

		setOnScripts("conductor", conductor);

		girlfriend = std::make_shared<objects::Character>(0, 0, songData.spectator, objects::CharacterType::GIRLFRIEND);
		scripts.push_back(girlfriend->script);

		boyfriend = std::make_shared<objects::Character>(0, 0, songData.player, objects::CharacterType::BOYFRIEND);
		scripts.push_back(boyfriend->script);

		dad = std::make_shared<objects::Character>(0, 0, songData.opponent, objects::CharacterType::DAD);
		scripts.push_back(dad->script);

		stage = std::make_shared<objects::Stage>(songData.stage, boyfriend, dad, girlfriend);
		add(stage);
		scripts.push_back(stage->script);

		defaultZoom = peach::Game::defaultCamera->zoom;

		scoreText = std::make_shared<peach::Text>(0, GetRenderHeight() - 55, "Score: 0 | Misses: 0 | Accuracy: 100.00%");
		scoreText->camera = camHUD;
		scoreText->borderSize = 2.0f;
		scoreText->size = 18.0f;
		scoreText->loadFont("assets/fonts/vcr.ttf");
		scoreText->screenCenter(peach::math::Axes::X);

		healthBar = std::make_shared<objects::HealthBar>(0, scoreText->position.y - 30, dad->barColor, boyfriend->barColor,
														 dad->characterIcon, boyfriend->characterIcon);
		healthBar->camera = camHUD;
		healthBar->position.x = (static_cast<float>(GetRenderWidth()) - healthBar->bar->hitbox.width) / 2.0f;
		add(healthBar);

		add(scoreText);

		const std::array<std::string, 4> ratings = {"sick", "good", "bad", "shit"};

		std::string noteskinPath = "assets/images/noteskins/funkin";

		for (const auto &rating: ratings) {
			peach::Sprite::precacheTexture(std::format("{}/judgements/{}.png", noteskinPath, rating));
		}

		for (uint8_t i = 0; i < 10; i++) {
			peach::Sprite::precacheTexture(std::format("{}/combo/num{}.png", noteskinPath, i));
		}

		comboGroup = std::make_shared<Group>();
		comboGroup->camera = camHUD;
		add(comboGroup);

		opponentField = std::make_shared<objects::notes::NoteField>(100.0f, 50.0f, 4, songData.speed, songData.opponentNotes, conductor);
		opponentField->setBotplay(true);
		opponentField->camera = camHUD;
		add(opponentField);

		for (const auto &lane: opponentField->members) {
			lane->onNoteHit.append([this](const auto &note) {
				std::array<std::string, 4> anims = {"singLEFT", "singDOWN", "singUP", "singRIGHT"};
				if (!dad->getCurrentAnimation()->name.starts_with("sing") ||
					!(note->sustainNote && dad->getCurrentAnimation()->currentFrame <= 2)) {
					dad->animation.play(anims[note->lane % 4], true);
					if (!note->sustainNote) {
						dad->holdTimer = 0.0f;
					}
				}
			});
		}

		setOnScripts("opponentField", opponentField);


		playerField = std::make_shared<objects::notes::NoteField>(static_cast<float>(GetRenderWidth()) / 2 + 100.0f, 50.0f, 4,
																  songData.speed, songData.playerNotes, conductor);
		playerField->camera = camHUD;
		playerField->onDeath.append([] { std::cout << "dead lol" << std::endl; });
		add(playerField);

		for (const auto &lane: playerField->members) {
			std::array<std::string, 4> anims = {"singLEFT", "singDOWN", "singUP", "singRIGHT"};
			lane->onNoteHit.append([this, anims, noteskinPath](const auto &note) {
				if (!boyfriend->getCurrentAnimation()->name.starts_with("sing") ||
					!(note->sustainNote && boyfriend->getCurrentAnimation()->currentFrame <= 2)) {
					boyfriend->animation.play(anims[note->lane % 4], true);

					if (!note->sustainNote) {
						boyfriend->holdTimer = 0.0f;
					}
				}

				SetMusicVolume(voicesPlayer, 1.0f);
				updateScoreText();
				healthBar->bar->progress = playerField->health;

				if (!note->sustainNote) {

					std::vector<std::string> splitCombo = peach::utilities::split(std::to_string(playerField->combo), "");
					std::ranges::reverse(splitCombo);

					uint8_t loop = 1;

					for (const auto &digit: splitCombo) {
						auto comboSpr =
								std::make_shared<peach::Sprite>(GetRenderWidth() * 0.507 - 36 * loop - 65, GetRenderHeight() * 0.44);
						comboSpr->loadTexture(std::format("{}/combo/num{}.png", noteskinPath, digit));

						comboSpr->acceleration.y = static_cast<float>(GetRandomValue(250, 300));
						comboSpr->velocity.y -= static_cast<float>(GetRandomValue(130, 150));
						comboSpr->velocity.x = static_cast<float>(GetRandomValue(-5, 5));

						comboGroup->add(comboSpr);

						peach::utilities::Timer::create(conductor->crochet / 1000.0f, [comboSpr, this] {
							peach::utilities::Tween::create({{&comboSpr->alpha, 0.0f}}, 0.2f, EASE_LINEAR,
															[this, comboSpr] { comboGroup->remove(comboSpr); });
						})->start();
						loop++;
					}


					std::string ratingStr = "shit";
					auto noteTime = abs(note->strumTime - conductor->time);
					if (noteTime <= 45.0f) {
						ratingStr = "sick";
					} else if (noteTime <= 90.0f) {
						ratingStr = "good";
					} else if (noteTime <= 135.0f) {
						ratingStr = "bad";
					}

					const auto ratingSpr = std::make_shared<peach::Sprite>(GetRenderWidth() * 0.474, GetRenderHeight() * 0.45 - 60);
					ratingSpr->loadTexture(std::format("{}/judgements/{}.png", noteskinPath, ratingStr));
					ratingSpr->position.x -= ratingSpr->hitbox.width / 2.0f;
					ratingSpr->position.y -= ratingSpr->hitbox.height / 2.0f;
					ratingSpr->acceleration.y = 550.0f;
					ratingSpr->acceleration.y = static_cast<float>(GetRandomValue(250, 300));
					ratingSpr->velocity.y -= static_cast<float>(GetRandomValue(130, 150));
					ratingSpr->velocity.x = static_cast<float>(GetRandomValue(-5, 5));
					comboGroup->add(ratingSpr);

					peach::utilities::Timer::create(conductor->crochet / 1000.0f, [ratingSpr, this] {
						peach::utilities::Tween::create({{&ratingSpr->alpha, 0.0f}}, 0.2, EASE_LINEAR,
														[ratingSpr, this] { comboGroup->remove(ratingSpr); });
					})->start();
				}
			});
			lane->onNoteMiss.append([this, anims](const auto &note) {
				updateScoreText();
				healthBar->bar->progress = playerField->health;
				if (boyfriend->animation.animationOffsets.contains(anims[note->lane] + "miss")) {
					boyfriend->animation.play(anims[note->lane] + "miss", true);
				} else {
					boyfriend->animation.play(anims[note->lane], true);
				}
				peach::sound::SoundManager::playSound(std::format("assets/sounds/missnote{}.ogg", GetRandomValue(1, 3)));
				boyfriend->holdTimer = 0.0f;
				SetMusicVolume(voicesPlayer, 0.0f);
			});
		}

		setOnScripts("playerField", playerField);

		conductor->onBeatHit.append([this](const auto beat) {
			callOnScripts("onBeatHit", beat);
			if (beat % boyfriend->danceEvery == 0) {
				if (boyfriend->canDance()) {
					boyfriend->dance();
				}
			}

			if (beat % dad->danceEvery == 0) {
				if (dad->canDance()) {
					dad->dance();
				}
			}

			if (beat % girlfriend->danceEvery == 0) {
				if (girlfriend->canDance()) {
					girlfriend->dance();
				}
			}

			healthBar->bumpIcons();

			constexpr float maxZoom = 1.35f;

			if (!easingCameraZoom && peach::Game::defaultCamera->zoom < maxZoom * defaultZoom && beat % 4 == 0) {
				peach::Game::defaultCamera->zoom += zoomIntensity * defaultZoom;
			}

			if (camHUD->zoom < maxZoom * defaultHUDZoom && beat % 4 == 0) {
				camHUD->zoom += hudZoomIntensity * defaultHUDZoom;
			}
			callOnScripts("onBeatHitPost", beat);
		});

		countdown = std::make_shared<objects::Countdown>(conductor->crochet / 1000.0f);
		countdown->onFinish.append([this] {
			callOnScripts("onCountdownFinish");
			remove(countdown);
			for (const auto &character: {dad, boyfriend, girlfriend}) {
				character->dance();
			}
			callOnScripts("onCountdownFinishPost");
		});
		countdown->onTick.append([this](const objects::CountdownTick tick) {
			callOnScripts("onCountdownTick", tick);
			for (const auto &character: {dad, boyfriend, girlfriend}) {
				if (static_cast<uint8_t>(tick) % character->danceEvery == 0) {
					character->dance();
				}
			}
			callOnScripts("onCountdownTickPost", tick);
		});
		countdown->camera = camHUD;
		countdown->start();
		add(countdown);

		conductor->start();

		callOnScripts("onCreatePost");
	}

	void PlayScene::update(const float delta) {
		if (pauseSubScene != nullptr) {
			if (!pauseSubScene->pending_close) {
				callOnScripts("onPausedUpdate", delta);
				pauseSubScene->update(delta);
				return;
			}
			conductor->resume();
			remove(pauseSubScene);
		}

		callOnScripts("onUpdate", delta);

		Scene::update(delta);

		conductor->update(delta);

		if (conductor->time >= GetMusicTimeLength(inst) * 1000.0f) {
			peach::Game::switchScene(std::make_unique<MainMenuScene>());
		}

		if (IsKeyPressed(KEY_ENTER)) {
			conductor->pause();
			pauseSubScene = std::make_unique<PauseSubScene>(songName, difficulty);
			pauseSubScene->camera = camHUD;
			callOnScripts("onPause");
			add(pauseSubScene);
			return;
		}

		constexpr float decayRate = 0.95f;
		const float dt = 60.0f * delta;

		peach::Game::defaultCamera->zoom = Lerp(defaultZoom, peach::Game::defaultCamera->zoom, pow(decayRate, dt));
		camHUD->zoom = Lerp(defaultHUDZoom, camHUD->zoom, pow(decayRate, dt));


		while (!events.empty() && events.front().time <= conductor->time) {
			auto event = events.front();
			if (event.name == "ZoomCamera") {
				const float zoom =
						event.parameters.contains("zoom") ? static_cast<float>(event.parameters["zoom"]) : peach::Game::defaultCamera->zoom;

				const float duration = event.parameters.contains("duration") ? static_cast<float>(event.parameters["duration"]) : 0.0f;

				const std::string ease =
						event.parameters.contains("easeDir")
								? static_cast<std::string>(event.parameters["ease"]) + static_cast<std::string>(event.parameters["easeDir"])
								: static_cast<std::string>(event.parameters["ease"]);


				easingCameraZoom = true;
				peach::utilities::Tween::create({{&peach::Game::defaultCamera->zoom, zoom}}, conductor->stepCrochet / 1000.0f * duration,
												peach::utilities::Tween::easeFromString(ease), [this] { easingCameraZoom = false; });

			} else if (event.name == "FocusCamera") {
				Vector2 target = Vector2Zero();

				events::CameraTarget targetObject;
				if (event.parameters.contains("char")) {
					if (event.parameters["char"].is_string()) { // because for some reason it can be a string sometimes???
						targetObject = static_cast<events::CameraTarget>(std::stoi(std::string(event.parameters["char"])));
					} else {
						targetObject = static_cast<events::CameraTarget>(event.parameters["char"]);
					}
				} else {
					targetObject = static_cast<events::CameraTarget>(event.parameters);
				}

				switch (targetObject) {
					case events::CameraTarget::GIRLFRIEND:
						target = girlfriend->getMidpoint() + girlfriend->cameraOffset;
						break;
					case events::CameraTarget::BOYFRIEND:
						target = boyfriend->getMidpoint() - Vector2{.x = 100.0f, .y = 100.0f} + boyfriend->cameraOffset;
						break;
					case events::CameraTarget::DAD:
						target = dad->getMidpoint() + Vector2{.x = 150.0f, .y = -100.0f} + dad->cameraOffset;
						break;
					default:
						break;
				}

				peach::Game::defaultCamera->follow = target;
			} else if (event.name == "Change BPM") {
				conductor->changeBPM(event.parameters["newBPM"]);
			}
			callOnScripts("onEvent", events.front().name);
			events.erase(events.begin());
		}

		callOnScripts("onUpdatePost", delta);
	}

	void PlayScene::updateScoreText() const {
		scoreText->setText(TextFormat("Score: %d | Misses: %d | Accuracy: %.2f%%", playerField->getScore(), playerField->getMisses(),
									  playerField->accuracy));
		scoreText->screenCenter(peach::math::Axes::X);
	}
} // namespace funkin::scenes
