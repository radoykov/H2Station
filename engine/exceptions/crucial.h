#pragma once
#include <exception>
#include <string>

namespace exceptions {
    class Crucial : public std::exception {
    private:
        std::string message;

    public:
        Crucial();

        explicit Crucial(const std::string &msg);

        const char *what() const noexcept override;
    };
}
