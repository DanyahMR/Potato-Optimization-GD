#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/CCParticleSystemQuad.hpp>
#include <Geode/modify/GameObject.hpp>

using namespace geode::prelude;

// Valores efectivos para el nivel actual. Se fijan una vez al entrar al nivel,
// así no se pueden cambiar a mitad de un intento.
static bool s_noGlow = false;
static bool s_noParticles = false;
static bool s_hideDeco = false;

class $modify(PotatoPlayLayer, PlayLayer) {
	bool init(GJGameLevel* level, bool dontCreateObjects) {
		auto mod = Mod::get();
		bool safe = mod->getSettingValue<bool>("pointercrate-mode");

		// Seguro: equivale al Low Detail Mode del juego.
		s_noGlow = mod->getSettingValue<bool>("disable-glow");

		// Agresivo: solo con el Modo Pointercrate apagado.
		s_noParticles = !safe && mod->getSettingValue<bool>("disable-particles");
		s_hideDeco = !safe && mod->getSettingValue<bool>("hide-decoration");

		return PlayLayer::init(level, dontCreateObjects);
	}
};

// Partículas: solo dentro de un nivel (los menús no se tocan).
class $modify(PotatoParticles, CCParticleSystemQuad) {
	void draw() {
		if (s_noParticles && PlayLayer::get()) return;
		CCParticleSystemQuad::draw();
	}
};

class $modify(PotatoObject, GameObject) {
	// Glow: no se crea el sprite de glow del objeto.
	void addGlow(std::string frame) {
		if (s_noGlow && PlayLayer::get()) return;
		GameObject::addGlow(frame);
	}

	// Decoración: fuerza invisibles los objetos sin hitbox.
	void setVisible(bool visible) {
		if (s_hideDeco && m_isDecoration && PlayLayer::get()) {
			GameObject::setVisible(false);
			return;
		}
		GameObject::setVisible(visible);
	}
};
