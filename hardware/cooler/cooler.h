#pragma once
namespace hardware {
    class CoreCooler {
    private:
        bool state;

    public:
        CoreCooler();

        ~CoreCooler();

        void simulate();

        bool getState() const;

        void setState(const bool);
    };
}
