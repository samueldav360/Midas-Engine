#pragma once
#include "Scene/Entity.h"
#include "Renderer/Camera2D.h"
#include "Renderer/Renderer2D.h"

namespace Midas {
    class Scene {
    protected:
        EntityManager entityManager;
        Camera2D camera;

    public:
        virtual ~Scene() = default;

        virtual void OnLoad() = 0;
        virtual void OnUpdate(float deltaTime) {
            entityManager.UpdateEntities(deltaTime);
        }
        virtual void OnRender() {
            Renderer2D::Clear();
            Renderer2D::BeginScene(camera);
            entityManager.Render();
        }
        virtual void OnUnload();
    };
}