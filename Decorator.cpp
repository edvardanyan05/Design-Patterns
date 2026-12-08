#include <iostream>

class Shape{
public:
    virtual void draw() = 0;
    virtual ~Shape() = default;
};

class Circle : public Shape{
public:
    void draw() override {
        std::cout << "Drawing Circle" << std::endl;
    }
};

class Rectangle : public Shape{
public:
    void draw() override {
        std::cout << "Drawing Rectangle" << std::endl;
    }
};

class ShapeDecorator : public Shape{
protected:
    Shape* decoratedShape;
public:
    ShapeDecorator(Shape* decoratedShape) : decoratedShape(decoratedShape) {}
};

class ColorDecorator : public ShapeDecorator{
private:
    std::string color;
public:
    ColorDecorator(Shape* decoratedShape, const std::string& color) : ShapeDecorator(decoratedShape), color(color) {}
    void draw() override {
        decoratedShape->draw();
        std::cout << "Color: " << color << std::endl;
    }
};

class BorderDecorator : public ShapeDecorator{
private:
    int borderWidth;
public:
    BorderDecorator(Shape* decoratedShape, int borderWidth) : ShapeDecorator(decoratedShape), borderWidth(borderWidth) {}
    void draw() override {
        decoratedShape->draw();
        std::cout << "Border Width: " << borderWidth << std::endl;
    }
};

int main() {
    Shape* circle = new Circle();
    Shape* coloredCircle = new ColorDecorator(circle, "Red");
    Shape* borderedColoredCircle = new BorderDecorator(coloredCircle, 5);

    std::cout << "Decorated Circle:" << std::endl;
    borderedColoredCircle->draw();

    delete borderedColoredCircle;
    delete coloredCircle;
    delete circle;

    return 0;
}