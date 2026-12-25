#pragma once
#include "Food.hpp"

// A plain cookie from the box. Serve it as it is for a COLD order,
// or microwave it first for a HOT order (don't let it burn!).
class Cookie : public Food
{
private:
    bool heated;
    bool burnt;

protected:
    std::string spriteName() const override;

public:
    Cookie();
    bool canGoInMicrowave() const override;
    bool isReady() const override;
    bool isBurnt() const override;
    void cook() override;
    void burn() override;
    ItemKind orderKind() const override;
    std::string status() const override;
};
