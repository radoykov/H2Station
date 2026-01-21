#pragma once

namespace fuel {
    class Water {
    private:
        float temperature;
        float level;

    public:
        Water();
        ~Water();
        void simulate();
        float getLevel() const;
        float getTemperature() const;
    };
}