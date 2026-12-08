#include "Engine/include/Scene/Scene.h"

namespace Midas {
    void Scene::OnUnload() {
        for (Entity* entity : entityManager.GetEntities()) {
            delete entity;
        }
    }
}