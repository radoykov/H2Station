#include "outputGases/gasTankApp.h"

/**
 * Oxygen output tank process.
 * Usage: outputGasO2 <config file> <command port> <telemetry port> <sync port>
 */
int main(int argc, char *argv[]) {
    return outputGases::runGasTankProcess<hardware::OxygenTraits>(argc, argv, CONFIG_DIR);
}
