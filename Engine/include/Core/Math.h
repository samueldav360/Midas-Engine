#pragma once
#include <cmath>
#include <algorithm>

namespace Midas {
    struct vec2 {
        float x;
        float y;
    };

    struct Circle {
        float r;
        vec2 center;
    };

    struct Rectangle {
        vec2 tamano;
        vec2 center;
    };

    struct CollisionInfo {
        bool hit = false;
        vec2 normal = { 0.0f, 0.0f };
        float penetration = 0.0f;
    };

    inline float DistX(const vec2& a, const vec2& b) {
        return b.x - a.x;
    }

    inline float DistY(const vec2& a, const vec2& b) {
        return b.y - a.y;
    }

    inline float Distance(const vec2& a, const vec2& b) {
        float dx = DistX(a, b);
        float dy = DistY(a, b);
        return std::sqrt(dx * dx + dy * dy);
    }

    inline vec2 vectorNormalCC(const Circle& circle1, const Circle& circle2) {
        float dist = Distance(circle1.center, circle2.center);
        if (dist == 0.0f) return { 0.0f, -1.0f };

        float dx = DistX(circle1.center, circle2.center) / dist;
        float dy = DistY(circle1.center, circle2.center) / dist;
        return { dx, dy };
    }

    inline vec2 vectorNormalRR(const Rectangle& rect1, const Rectangle& rect2) {
        float dx = DistX(rect1.center, rect2.center);
        float dy = DistY(rect1.center, rect2.center);

        float overlapX = (rect1.tamano.x * 0.5f + rect2.tamano.x * 0.5f) - std::abs(dx);
        float overlapY = (rect1.tamano.y * 0.5f + rect2.tamano.y * 0.5f) - std::abs(dy);

        float sx = (dx < 0.0f) ? -1.0f : 1.0f;
        float sy = (dy < 0.0f) ? -1.0f : 1.0f;

        if (overlapX < overlapY) {
            return { 1.0f * sx, 0.0f };
        } else if (overlapY < overlapX) {
            return { 0.0f, 1.0f * sy };
        } else {
            return { 0.7071f * sx, 0.7071f * sy };
        }
    }

    inline vec2 vectorNormalRC(const Rectangle& rect, const Circle& circle) {
        float halfW = rect.tamano.x * 0.5f;
        float halfH = rect.tamano.y * 0.5f;

        float minX = rect.center.x - halfW;
        float maxX = rect.center.x + halfW;
        float minY = rect.center.y - halfH;
        float maxY = rect.center.y + halfH;

        vec2 closest = {
            std::clamp(circle.center.x, minX, maxX),
            std::clamp(circle.center.y, minY, maxY)
        };

        float dx = DistX(closest, circle.center);
        float dy = DistY(closest, circle.center);
        float dist = std::sqrt(dx * dx + dy * dy);

        if (dist == 0.0f) {
            float penLeft   = circle.center.x - minX;
            float penRight  = maxX - circle.center.x;
            float penTop    = circle.center.y - minY;
            float penBottom = maxY - circle.center.y;

            float minPen = std::min({ penLeft, penRight, penTop, penBottom });
            if (minPen == penLeft)   return { -1.0f,  0.0f };
            if (minPen == penRight)  return {  1.0f,  0.0f };
            if (minPen == penTop)    return {  0.0f, -1.0f };
            return { 0.0f, 1.0f };
        }
        return { dx / dist, dy / dist };
    }

    inline vec2 vectorNormalCR(const Circle& circle, const Rectangle& rect) {
        vec2 n = vectorNormalRC(rect, circle);
        return { -n.x, -n.y };
    }

    inline bool CollisionRR(const Rectangle& rect1, const Rectangle& rect2) {
        float dx = std::abs(DistX(rect1.center, rect2.center));
        float dy = std::abs(DistY(rect1.center, rect2.center));

        return dx < (rect1.tamano.x / 2.0f + rect2.tamano.x / 2.0f) &&
               dy < (rect1.tamano.y / 2.0f + rect2.tamano.y / 2.0f);
    }

    inline bool CollisionCC(const Circle& circle1, const Circle& circle2) {
        float distance = Distance(circle1.center, circle2.center);
        return distance < (circle1.r + circle2.r);
    }

    inline bool CollisionRC(const Rectangle& rect, const Circle& circle) {
        float halfW = rect.tamano.x / 2.0f;
        float halfH = rect.tamano.y / 2.0f;

        float closestX = std::max(rect.center.x - halfW, std::min(circle.center.x, rect.center.x + halfW));
        float closestY = std::max(rect.center.y - halfH, std::min(circle.center.y, rect.center.y + halfH));

        return Distance({ closestX, closestY }, circle.center) < circle.r;
    }

    inline bool checkCollisionshape(const Rectangle& rect, const Circle& circle) {
        return CollisionRC(rect, circle);
    }

    inline bool checkCollisionshape(const Circle& circle, const Rectangle& rect) {
        return CollisionRC(rect, circle);
    }

    inline bool checkCollisionshape(const Rectangle& rect1, const Rectangle& rect2) {
        return CollisionRR(rect1, rect2);
    }

    inline bool checkCollisionshape(const Circle& circle1, const Circle& circle2) {
        return CollisionCC(circle1, circle2);
    }


}