#include "Player.h"

float Player::getSpeed() const
{
    return speed;
}
float Player::getX() const
{
    return x;
}
float Player::getY() const
{
    return y;
}

int Player::getWidth() const
{
    return width;
}
int Player::getHeight() const
{
    return height;
}

void Player::setX(float X)
{
    x = X;
}
void Player::setY(float Y)
{
    y = Y;
}