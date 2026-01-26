#pragma once
// H2 tank logic
// O2 will be released during production

namespace hardware {
    class H2 {
    private:
        int pressure;

    public:
        H2();

        ~H2();


        int getPressure() const;
    };
}
