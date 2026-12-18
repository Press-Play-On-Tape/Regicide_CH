#pragma once

#include "../platform/CHGamePlatform.h"
#include "Enums.h"


// The original kept the sound setting in a Pokitto cookie. On CHGame it is a
// save:: record in flash. saveCookie() only marks it changed: flush() writes
// it, between gfx_wait() and the flush (Regicide_CH.ino), so the game can
// call saveCookie() wherever the original did.

class GameCookie {

	public:

		static constexpr uint32_t Magic = save::magic("Rgcd");
		static constexpr uint8_t Version = 1;

		uint8_t initialised;
		SoundEffects sfx = SoundEffects::Both;

	private:

		static bool dirty;

	public:

		void initialise() {

			this->initialised = COOKIE_INITIALISED;
			this->sfx = SoundEffects::Both;
			this->saveCookie();

		}

		void load() {

			if (!save::load(Magic, Version, *this) || this->initialised != COOKIE_INITIALISED) {
				this->initialise();
			}
			else {
				dirty = false;
			}

		}

		void saveCookie() {

			dirty = true;

		}

		void flush() {

			if (dirty) {
				save::store(Magic, Version, *this);
				dirty = false;
			}

		}

};
