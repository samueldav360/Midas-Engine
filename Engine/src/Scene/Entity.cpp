#include "Engine/include/Scene/Entity.h"
#include "Renderer/Renderer2D.h"

namespace Midas {
    void Entity::AddRectangle(const Rectangle& rect) {
        rectangulos.push_back(rect);
    }

    void Entity::AddCircle(const Circle& circle) {
        circulos.push_back(circle);
    }

    void Entity::UpdatePhysics(float deltaTime) {
        if (esEstatico) return;
        velocidad.x += aceleracion.x * deltaTime;
        velocidad.y += aceleracion.y * deltaTime;
        posicion.x += velocidad.x * deltaTime;
        posicion.y += velocidad.y * deltaTime;
    }

    void EntityManager::AddEntity(Entity* entity) {
        entities.push_back(entity);
    }

    void EntityManager::UpdateEntities(float deltaTime) {
        for (Entity* entity : entities) {
            entity->UpdatePhysics(deltaTime);
        }

        for (size_t i = 0; i < entities.size(); ++i) {
            for (size_t j = i + 1; j < entities.size(); ++j) {
                Entity* a = entities[i];
                Entity* b = entities[j];
                if ((a->esEstatico && b->esEstatico) || !a->esSolido || !b->esSolido) {
                    continue;
                }

                CollisionInfo info = a->CheckCollision(*b);
                if (info.hit) {
                    float invMassA = a->esEstatico ? 0.0f : 1.0f;
                    float invMassB = b->esEstatico ? 0.0f : 1.0f;
                    float totalInvMass = invMassA + invMassB;

                    vec2 correccion = {
                        info.normal.x * (info.penetration / totalInvMass),
                        info.normal.y * (info.penetration / totalInvMass)
                    };
                    a->posicion.x -= correccion.x * invMassA;
                    a->posicion.y -= correccion.y * invMassA;
                    b->posicion.x += correccion.x * invMassB;
                    b->posicion.y += correccion.y * invMassB;

                    vec2 velRelativa = { b->velocidad.x - a->velocidad.x, b->velocidad.y - a->velocidad.y };
                    float velEnNormal = velRelativa.x * info.normal.x + velRelativa.y * info.normal.y;

                    if (velEnNormal < 0.0f) {
                        float rebote = 0.0f;
                        float impulso = -(1.0f + rebote) * velEnNormal / totalInvMass;

                        a->velocidad.x -= impulso * invMassA * info.normal.x;
                        a->velocidad.y -= impulso * invMassA * info.normal.y;
                        b->velocidad.x += impulso * invMassB * info.normal.x;
                        b->velocidad.y += impulso * invMassB * info.normal.y;
                    }
                }
            }
        }

        Cleanup();
    }

    const std::vector<Entity*>& EntityManager::GetEntities() const {
        return entities;
    }

    void EntityManager::Cleanup() {
        for (auto it = entities.begin(); it != entities.end(); ) {
            if ((*it)->destruir) {
                delete *it;
                it = entities.erase(it);
            } else {
                ++it;
            }
        }
    }

    void EntityManager::Render() {
        for (Entity* entity : entities) {
            if (entity->textura != nullptr) {
                Renderer2D::DrawQuad(entity->posicion, entity->tamanoSprite, *entity->textura, {1.0f, 1.0f, 1.0f, 1.0f}, entity->rotacion);
            }
        }
    }

    CollisionInfo Entity::CheckCollision(const Entity& other) const {
        if (!esSolido || !other.esSolido) return {};

        for (const auto& rect1 : rectangulos) {
            Rectangle r1 = { rect1.tamano, { posicion.x + rect1.center.x, posicion.y + rect1.center.y } };

            for (const auto& rect2 : other.rectangulos) {
                Rectangle r2 = { rect2.tamano, { other.posicion.x + rect2.center.x, other.posicion.y + rect2.center.y } };
                if (checkCollisionshape(r1, r2)) {
                    return { true, { 0.0f, -1.0f }, 0.0f };
                }
            }

            for (const auto& circle2 : other.circulos) {
                Circle c2 = { circle2.r, { other.posicion.x + circle2.center.x, other.posicion.y + circle2.center.y } };
                if (checkCollisionshape(r1, c2)) {
                    return { true, { 0.0f, -1.0f }, 0.0f };
                }
            }
        }

        for (const auto& circle1 : circulos) {
            Circle c1 = { circle1.r, { posicion.x + circle1.center.x, posicion.y + circle1.center.y } };

            for (const auto& rect2 : other.rectangulos) {
                Rectangle r2 = { rect2.tamano, { other.posicion.x + rect2.center.x, other.posicion.y + rect2.center.y } };
                if (checkCollisionshape(c1, r2)) {
                    return { true, { 0.0f, -1.0f }, 0.0f };
                }
            }

            for (const auto& circle2 : other.circulos) {
                Circle c2 = { circle2.r, { other.posicion.x + circle2.center.x, other.posicion.y + circle2.center.y } };
                if (checkCollisionshape(c1, c2)) {
                    return { true, { 0.0f, -1.0f }, 0.0f };
                }
            }
        }

        return {};
    }
}