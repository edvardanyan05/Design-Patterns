#include <iostream>
#include <memory>

class ICommand {
public:
    virtual ~ICommand() = default;
    virtual void execute() = 0;
    virtual void undo() = 0;
};

class Light {
public:
    void on() {
        isOn_ = true;
        std::cout << "Light is ON\n";
    }

    void off() {
        isOn_ = false;
        std::cout << "Light is OFF\n";
    }

private:
    bool isOn_ = false;
};

class TurnOnLightCommand : public ICommand {
public:
    explicit TurnOnLightCommand(Light& light) : light_(light) {}

    void execute() override {
        light_.on();
    }

    void undo() override {
        light_.off();
    }

private:
    Light& light_;
};

int main() {
    Light lamp;
    std::unique_ptr<ICommand> cmd = std::make_unique<TurnOnLightCommand>(lamp);

    cmd->execute();
    cmd->undo();

    return 0;
}