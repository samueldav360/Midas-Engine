#pragma once
#include "Renderer/Texture.h"
#include "Core/Math.h"
#include <vector>
#include <string>

namespace Midas {
    class Entity {
    private:

        std::vector<Rectangle> rectangulos;
        std::vector<Circle> circulos;

    public:
        std::string nombre = "Entidad";
        vec2 posicion  = { 0.0f, 0.0f };
        vec2 velocidad = { 0.0f, 0.0f };
        vec2 aceleracion = { 0.0f, 0.0f };
        bool esSolido = true;
        bool estaColisionando = false;
        bool esEstatico = false;
        float rotacion = 0.0f;
        bool destruir = false;

        float masa = 0;
        
        Texture* textura = nullptr;
        vec2 tamanoSprite = { 32.0f, 32.0f };
        CollisionInfo CheckCollision(const Entity& other) const;
        Entity() = default;
        virtual ~Entity() = default;
        
        Entity(const std::string& nombre, const vec2& posicion, const vec2& velocidad, const vec2& aceleracion, bool esSolido)
            : nombre(nombre), posicion(posicion), velocidad(velocidad), aceleracion(aceleracion), esSolido(esSolido) {}
        
        void AddRectangle(const Rectangle& rect);
        void AddCircle(const Circle& circle);
        void UpdatePhysics(float deltaTime);
    };
    
    class staticBody : public Entity {
    public:
        staticBody(const std::string& nombre, const vec2& posicion, const vec2& tamano, bool esSolido)
            : Entity(nombre, posicion, { 0.0f, 0.0f }, { 0.0f, 0.0f }, esSolido) {
            AddRectangle({ tamano, { 0.0f, 0.0f } });
            esEstatico = true;
        }
    };

    class dynamicBody : public Entity {
    public:
        dynamicBody(const std::string& nombre, const vec2& posicion, const vec2& velocidad, const vec2& aceleracion, const vec2& tamano, bool esSolido)
            : Entity(nombre, posicion, velocidad, aceleracion, esSolido) {
            AddRectangle({ tamano, { 0.0f, 0.0f } });
        }
    };

    class EntityManager {
    private:
        std::vector<Entity*> entities;

    public:
        void AddEntity(Entity* entity);
        void Cleanup();
        void Render();
        void UpdateEntities(float deltaTime);
        const std::vector<Entity*>& GetEntities() const;
    };
}
