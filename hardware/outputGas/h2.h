#pragma once
// H2 tank logic
// O2 will be released during production

namespace outputGases {
    class H2 {
    private:
        int pressure;

    public:
        H2();

        ~H2();

        void simulate();

        int getPressure() const;
    };
} // output
