#include "SceneSystem.h"
#include <SDL2/SDL.h>
#include "InputSystem.h"
#include "PhysicalSystem.h"
#include "RenderSystem.h"

void SceneManager::registerScene(std::string id, IScene* scene) {
	scenes.emplace(id, scene);
}

void SceneManager::switchScene(std::string id) {
    auto it = scenes.find(id);
    if (it != scenes.end()) {
        currentScene = it->second;
    }
}

void SceneManager::update(float dt) {
    if (!currentScene) return;

    currentScene->update(dt);

    if (currentScene->getStatus() == SceneStatus::Finished) {
        std::string nextId = currentScene->nextScene();
        currentScene->reset();
        switchScene(nextId);
    }
}

void SceneManager::render() {
	if (currentScene) {
		currentScene->render();
	}
}

IScene* SceneManager::getCurrentScene()
{
	return currentScene;
}