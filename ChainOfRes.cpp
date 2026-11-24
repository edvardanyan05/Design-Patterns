#include <iostream>

class Handler {
    Handler* nextHandler;
public:
    Handler() : nextHandler(nullptr) {}

    Handler* setNext(Handler* handler) {
        nextHandler = handler;
        return handler;
    }

    virtual void handleRequest(int request) {
        if (nextHandler) {
            nextHandler->handleRequest(request);
        } else {
            std::cout << "No handler available for request: " << request << "\n";
        }
    }
};

class Dollar50Handler : public Handler {
public:
    void handleRequest(int request) override {
        if (request % 50 == 0) {
            std::cout << "Number of $50 bills: " << request / 50 << "\n";
            std::cout << "Request handled by Dollar50Handler\n";
        } else {
            std::cout << "Number of $50 bills: " << request / 50 << "\n";
            request %= 50;
            Handler::handleRequest(request);
        }
    }
};

class Dollar20Handler : public Handler {
public:
    void handleRequest(int request) override {
        if (request % 20 == 0) {
            std::cout << "Number of $20 bills: " << request / 20 << "\n";
            std::cout << "Request handled by Dollar20Handler\n";
        } else {
            std::cout << "Number of $20 bills: " << request / 20 << "\n";
            request %= 20;
            Handler::handleRequest(request);
        }
    }
};

class Dollar10Handler : public Handler {
public:
    void handleRequest(int request) override {
        if (request % 10 == 0) {
            std::cout << "Number of $10 bills: " << request / 10 << "\n";
            std::cout << "Request handled by Dollar10Handler\n";
        } else {
            std::cout << "Number of $10 bills: " << request / 10 << "\n";
            request %= 10;
            Handler::handleRequest(request);
        }
    }
};

int main() {
    Dollar50Handler* dollar50Handler = new Dollar50Handler();
    dollar50Handler->setNext(new Dollar20Handler())->setNext(new Dollar10Handler());

    int requestAmount_1 = 130;
    std::cout << "Handling request for amount: $" << requestAmount_1 << "\n";
    dollar50Handler->handleRequest(requestAmount_1);

    int requestAmount_2 = 75;
    std::cout << "\nHandling request for amount: $" << requestAmount_2 << "\n";
    dollar50Handler->handleRequest(requestAmount_2);

    int requestAmount_3 = 5;
    std::cout << "\nHandling request for amount: $" << requestAmount_3 << "\n";
    dollar50Handler->handleRequest(requestAmount_3);

    return 0;
}