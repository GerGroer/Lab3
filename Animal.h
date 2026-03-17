#pragma once
class Animal
{
public:
    virtual void breathe() const;
    virtual void eat() const;
    virtual ~Animal() = default;
};

