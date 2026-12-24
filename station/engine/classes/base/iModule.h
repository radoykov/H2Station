#pragma once
#include <string>
#include <map>
#include "nlohmann/json.hpp"

namespace software {
    /**
     * @brief The kinds of module the station manages. The string form doubles
     *        as the cloud topic segment ("stack", "water", ...), so the two
     *        always agree — see segmentOf() / typeFromSegment().
     */
    enum class ModuleType { Stack, Water, Cooler, Hydrogen, Oxygen };

    /**
     * @brief A settable analog setpoint, uniform across module types. Discrete
     *        actions (H2/O2 refuel start/stop) stay on the typed command path;
     *        this covers the continuous controls the manager can drive directly.
     */
    enum class Param { CurrentDensity, Flow, Valve };

    /**
     * @brief A module's self-description for the cloud inventory report: its
     *        identity, the raw config (every limit, straight from the module's
     *        props — no hand-maintained copy), and a snapshot of its current
     *        derived gauges.
     */
    struct ModuleDescriptor {
        std::string type;                  // topic segment, e.g. "hydrogen"
        std::string id;
        std::string name;
        nlohmann::json config;             // the module's config struct (limits)
        std::map<std::string, double> gauges;   // live derived values (fillFraction, ...)
    };

    /**
     * @brief Uniform handle every engine-side module exposes, so the station
     *        manager can index, describe, command and safe-stop any module
     *        without knowing its concrete type. Identity (getId/getName) is
     *        provided by Base; the rest is module-specific.
     */
    class IModule {
    public:
        virtual ~IModule() = default;

        virtual ModuleType type() const = 0;
        virtual const std::string &getId() const = 0;
        virtual std::string getName() const = 0;

        /** @brief Its hardware is sending telemetry right now. */
        virtual bool isOnline() const = 0;

        /** @brief Its hardware was online and went silent. */
        virtual bool isLost() const = 0;

        /** @brief Config limits + a live gauge snapshot for the inventory feed. */
        virtual ModuleDescriptor describe() const = 0;

        /** @brief Drive one analog setpoint. False if the param doesn't apply
         *         to this module or the value is out of range. */
        virtual bool setParameter(Param p, double value) = 0;

        /** @brief Force the actuator to a safe resting state (used on removal). */
        virtual void safeStop() = 0;
    };

    const char *segmentOf(ModuleType t);

    bool typeFromSegment(const std::string &s, ModuleType &out);

    bool paramFromName(const std::string &s, Param &out);

    void to_json(nlohmann::json &j, const ModuleDescriptor &d);
}
