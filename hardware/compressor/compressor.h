#pragma once

namespace hardware {
    class Compressor {
    private:
        float valve;
        float flow;


    public:
        Compressor();

        ~Compressor();
    };
}
