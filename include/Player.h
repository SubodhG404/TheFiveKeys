#pragma once

class Player
{
private:
    const float speed = 250.0f;
    float x = 100.0f;
    float y = 100.0f;
    int width = 20;
    int height = 50;

public:
    float getSpeed() const;
    float getX() const;
    float getY() const;
    int getWidth() const;
    int getHeight() const;
    void setX(float X);
    void setY(float Y);
};