type Region = "local" | "europe" | "world"

const REGION_LABELS: Record<Region, string> = {
  local: "Founding",
  europe: "Europe",
  world: "Worldwide",
}

const stations: { city: string; country: string; region: Region; active: boolean }[] = [
  { city: "Sofia", country: "Bulgaria", region: "local", active: true },
  { city: "Berlin", country: "Germany", region: "europe", active: true },
  { city: "Paris", country: "France", region: "europe", active: true },
  { city: "London", country: "United Kingdom", region: "europe", active: true },
  { city: "Amsterdam", country: "Netherlands", region: "europe", active: true },
  { city: "Munich", country: "Germany", region: "europe", active: true },
  { city: "Copenhagen", country: "Denmark", region: "europe", active: false },
  { city: "Madrid", country: "Spain", region: "europe", active: true },
  { city: "Warsaw", country: "Poland", region: "europe", active: true },
  { city: "New York", country: "United States", region: "world", active: true },
  { city: "Los Angeles", country: "United States", region: "world", active: true },
  { city: "Tokyo", country: "Japan", region: "world", active: true },
  { city: "São Paulo", country: "Brazil", region: "world", active: false },
  { city: "Dubai", country: "UAE", region: "world", active: true },
  { city: "Singapore", country: "Singapore", region: "world", active: true },
  { city: "Sydney", country: "Australia", region: "world", active: true },
]

const REGION_ORDER: Region[] = ["local", "europe", "world"]

export function NetworkSection() {
  const activeCount = stations.filter((s) => s.active).length

  return (
    <section id="map" className="relative bg-white px-6 py-24 dark:bg-[#050e1a]">
      <div className="mx-auto max-w-6xl">
        {/* Heading */}
        <div className="text-center">
          <p className="font-mono text-xs font-medium uppercase tracking-widest text-emerald-500 dark:text-emerald-400">
            Our Network
          </p>
          <h2 className="mt-2 text-3xl font-bold text-slate-900 sm:text-4xl dark:text-white">
            {stations.length} stations across 4 continents
          </h2>
          <p className="mt-2 text-sm text-slate-500 dark:text-white/40">
            From our founding station in Sofia to a growing global grid — {activeCount} active right now.
          </p>
        </div>

        {/* Grouped grid */}
        <div className="mt-14 space-y-12">
          {REGION_ORDER.map((region) => {
            const items = stations.filter((s) => s.region === region)
            if (items.length === 0) return null
            return (
              <div key={region}>
                <div className="mb-4 flex items-center gap-3">
                  <h3 className="font-mono text-xs font-semibold uppercase tracking-widest text-slate-400 dark:text-white/40">
                    {REGION_LABELS[region]}
                  </h3>
                  <span className="text-xs text-slate-400 dark:text-white/30">{items.length}</span>
                  <div className="h-px flex-1 bg-slate-200 dark:bg-white/10" />
                </div>

                <div className="grid grid-cols-2 gap-3 sm:grid-cols-3 lg:grid-cols-4">
                  {items.map((station) => (
                    <div
                      key={station.city}
                      className="group flex items-center gap-3 rounded-xl border border-slate-200 bg-slate-50/50 px-4 py-3 transition-colors hover:border-emerald-500/40 dark:border-white/10 dark:bg-white/[0.02] dark:hover:border-emerald-400/30"
                    >
                      <span className="relative flex h-2.5 w-2.5 shrink-0 items-center justify-center">
                        {station.active && (
                          <span className="absolute inline-flex h-full w-full animate-ping rounded-full bg-emerald-400 opacity-60" />
                        )}
                        <span
                          className={`relative inline-flex h-2.5 w-2.5 rounded-full ${
                            station.active ? "bg-emerald-500" : "bg-amber-500"
                          }`}
                        />
                      </span>
                      <div className="min-w-0">
                        <p className="truncate text-sm font-semibold text-slate-900 dark:text-white">
                          {station.city}
                        </p>
                        <p className="truncate text-xs text-slate-500 dark:text-white/40">{station.country}</p>
                      </div>
                    </div>
                  ))}
                </div>
              </div>
            )
          })}
        </div>

        {/* Legend */}
        <div className="mt-12 flex items-center justify-center gap-6 text-xs text-slate-500 dark:text-white/40">
          <span className="flex items-center gap-2">
            <span className="inline-flex h-2.5 w-2.5 rounded-full bg-emerald-500" />
            Active
          </span>
          <span className="flex items-center gap-2">
            <span className="inline-flex h-2.5 w-2.5 rounded-full bg-amber-500" />
            Offline
          </span>
        </div>
      </div>
    </section>
  )
}
