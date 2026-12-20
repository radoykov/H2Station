#include "outputGases/gasTankApp.h"

/**
 * Hydrogen output tank process.
 * Usage: outputGasH2 <config file> <command port> <telemetry port> <sync port>
 */
int main(int argc, char *argv[]) {
    return outputGases::runGasTankProcess<hardware::HydrogenTraits>(argc, argv, CONFIG_DIR);
}
