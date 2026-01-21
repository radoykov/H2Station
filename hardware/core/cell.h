#pragma once

namespace core {
    class Cell {
    private:
        float temperature;
        float voltage;
        float current;
    public:
        Cell();

        ~Cell();

        void simulate();
        float getTemperature() const;
        float getVoltage() const;
        float getCurrent() const;
    };
}