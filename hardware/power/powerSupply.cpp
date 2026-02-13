#include "powerSupply.h"

hardware::PowerSupply::PowerSupply() : max_total_power_kW(0), conversion_efficiency(0), dc_voltage_max(0),
                                       dc_current_max(0), current_power_output_kW(0) {
}

hardware::PowerSupply::~PowerSupply() {
}