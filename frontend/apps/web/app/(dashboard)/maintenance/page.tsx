import Link from "next/link"

// ── Types ─────────────────────────────────────────────────────────────────────

type Priority = "HIGH" | "MEDIUM" | "LOW"
type StationStatus = "active" | "maintenance" | "offline"

type AssignedStation = {
  id: string
  name: string
  city: string
  status: StationStatus
  openFaults: number
  lastInspection: string
  priority: Priority
}

type RecentActivity = {
  id: string
  timestamp: string
  stationId: string
  action: string
}

// ── Mock data ─────────────────────────────────────────────────────────────────

const assignedStations: AssignedStation[] = [
  { id: "sofia-hq",       name: "Sofia HQ",       city: "Sofia, Bulgaria",        status: "active",      openFaults: 2, lastInspection: "2026-05-28", priority: "HIGH"   },
  { id: "warsaw-expo",    name: "Warsaw Expo",    city: "Warsaw, Poland",         status: "active",      openFaults: 1, lastInspection: "2026-06-01", priority: "MEDIUM" },
  { id: "copenhagen-h",   name: "Copenhagen H",   city: "Copenhagen, Denmark",    status: "maintenance", openFaults: 3, lastInspection: "2026-05-20", priority: "HIGH"   },
  { id: "amsterdam-port", name: "Amsterdam Port", city: "Amsterdam, Netherlands", status: "active",      openFaults: 0, lastInspection: "2026-06-03", priority: "LOW"    },
]

const recentActivity: RecentActivity[] = [
  { id: "ra1", timestamp: "2026-06-06 08:30", stationId: "sofia-hq",       action: "Replaced pressure sensor P3 — unit tested and cleared" },
  { id: "ra2", timestamp: "2026-06-05 15:00", stationId: "warsaw-expo",    action: "Cooling system serviced — coolant topped up and flow verified" },
  { id: "ra3", timestamp: "2026-06-05 11:20", stationId: "copenhagen-h",   action: "Compressor inspection — bearing wear found, part ordered" },
  { id: "ra4", timestamp: "2026-06-04 14:45", stationId: "amsterdam-port", action: "Dispenser D1 nozzle cleaned and calibrated" },
  { id: "ra5", timestamp: "2026-06-03 09:00", stationId: "sofia-hq",       action: "Quarterly safety inspection completed — all systems nominal" },
  { id: "ra6", timestamp: "2026-06-02 16:30", stationId: "copenhagen-h",   action: "Emergency shutoff valve tested — response within spec" },
]

// ── Sub-components ────────────────────────────────────────────────────────────

function StatusBadge({ status }: { status: StationStatus }) {
  const styles = {
    active:      "bg-emerald-50 text-emerald-700 border-emerald-200 dark:bg-emerald-500/20 dark:text-emerald-400 dark:border-emerald-500/30",
    maintenance: "bg-amber-50 text-amber-700 border-amber-200 dark:bg-amber-500/20 dark:text-amber-400 dark:border-amber-500/30",
    offline:     "bg-red-50 text-red-700 border-red-200 dark:bg-red-500/20 dark:text-red-400 dark:border-red-500/30",
  }
  const labels = {
    active:      "Active",
    maintenance: "Maintenance",
    offline:     "Offline",
  }
  return (
    <span className={`inline-flex rounded border px-2 py-0.5 text-[10px] font-semibold uppercase tracking-wide ${styles[status]}`}>
      {labels[status]}
    </span>
  )
}

function PriorityBadge({ priority }: { priority: Priority }) {
  const styles: Record<Priority, string> = {
    HIGH:   "text-red-600 dark:text-red-400",
    MEDIUM: "text-amber-600 dark:text-amber-400",
    LOW:    "text-emerald-600 dark:text-emerald-400",
  }
  return (
    <span className={`text-xs font-semibold ${styles[priority]}`}>
      {priority}
    </span>
  )
}

// ── Page ──────────────────────────────────────────────────────────────────────

export default function MaintenanceOverviewPage() {
  const totalFaults = assignedStations.reduce((sum, s) => sum + s.openFaults, 0)

  return (
    <div className="space-y-8 p-6">
      {/* Header */}
      <div className="flex items-start justify-between">
        <div>
          <h1 className="text-xl font-bold text-slate-900 dark:text-white">My Assigned Stations</h1>
          <p className="mt-1 text-sm text-slate-500 dark:text-white/50">
            Engineer: <span className="text-slate-700 font-medium dark:text-white/80">Alex Petrov</span>
          </p>
        </div>
        <div className="flex items-center gap-3">
          {totalFaults > 0 && (
            <span className="flex items-center gap-1.5 rounded-lg border border-red-200 bg-red-50 px-3 py-1.5 text-xs font-semibold text-red-700 dark:border-red-500/30 dark:bg-red-500/10 dark:text-red-400">
              <span className="h-1.5 w-1.5 rounded-full bg-red-500 animate-pulse" />
              {totalFaults} open faults
            </span>
          )}
        </div>
      </div>

      {/* Assigned station cards */}
      <div className="grid gap-4 sm:grid-cols-2 lg:grid-cols-4">
        {assignedStations.map((station) => (
          <div
            key={station.id}
            className="flex flex-col rounded-xl border border-slate-200 bg-white p-4 shadow-sm dark:border-white/10 dark:bg-slate-900 dark:shadow-none"
          >
            {/* Top row */}
            <div className="flex items-start justify-between gap-2">
              <div>
                <span className="rounded bg-slate-100 px-1.5 py-0.5 font-mono text-[9px] text-slate-500 dark:bg-white/10 dark:text-white/60">
                  {station.id.toUpperCase()}
                </span>
                <p className="mt-1.5 font-semibold text-slate-900 dark:text-white">{station.name}</p>
                <p className="text-xs text-slate-400 dark:text-white/40">{station.city}</p>
              </div>
              <StatusBadge status={station.status} />
            </div>

            {/* Faults */}
            <div className="mt-4 flex items-center gap-2">
              {station.openFaults > 0 ? (
                <span className="flex items-center gap-1.5 rounded-full border border-red-200 bg-red-50 px-2.5 py-0.5 text-xs font-semibold text-red-700 dark:border-red-500/30 dark:bg-red-500/10 dark:text-red-400">
                  {station.openFaults} {station.openFaults === 1 ? "fault" : "faults"}
                </span>
              ) : (
                <span className="flex items-center gap-1.5 rounded-full border border-emerald-200 bg-emerald-50 px-2.5 py-0.5 text-xs font-semibold text-emerald-700 dark:border-emerald-500/30 dark:bg-emerald-500/10 dark:text-emerald-400">
                  No open faults
                </span>
              )}
            </div>

            {/* Meta */}
            <div className="mt-3 space-y-1.5 border-t border-slate-200 pt-3 dark:border-white/10">
              <div className="flex items-center justify-between">
                <span className="text-xs text-slate-400 dark:text-white/40">Last inspection</span>
                <span className="font-mono text-xs text-slate-600 dark:text-white/60">{station.lastInspection}</span>
              </div>
              <div className="flex items-center justify-between">
                <span className="text-xs text-slate-400 dark:text-white/40">Priority</span>
                <PriorityBadge priority={station.priority} />
              </div>
            </div>

            {/* CTA */}
            <div className="mt-4">
              <Link
                href={`/maintenance/station/${station.id}`}
                className="block w-full rounded-lg border border-slate-200 bg-white py-2 text-center text-xs font-medium text-slate-600 hover:bg-slate-100 hover:text-slate-900 transition-colors dark:border-white/10 dark:bg-white/5 dark:text-white/70 dark:hover:bg-white/10 dark:hover:text-white"
              >
                View Station
              </Link>
            </div>
          </div>
        ))}
      </div>

      {/* Recent activity */}
      <div>
        <h2 className="mb-4 text-sm font-semibold text-slate-700 dark:text-white/80">Recent Activity</h2>
        <div className="rounded-xl border border-slate-200 bg-white shadow-sm overflow-hidden dark:border-white/10 dark:bg-slate-900 dark:shadow-none">
          <div className="divide-y divide-slate-100 dark:divide-white/5">
            {recentActivity.map((item) => (
              <div key={item.id} className="flex items-start gap-4 px-4 py-3">
                <span className="mt-0.5 flex-shrink-0 font-mono text-[10px] text-slate-400 dark:text-white/30">{item.timestamp}</span>
                <Link
                  href={`/maintenance/station/${item.stationId}`}
                  className="flex-shrink-0 font-mono text-[10px] text-emerald-600 hover:text-emerald-700 transition-colors dark:text-emerald-400 dark:hover:text-emerald-300"
                >
                  {item.stationId}
                </Link>
                <p className="text-xs text-slate-600 leading-relaxed dark:text-white/60">{item.action}</p>
              </div>
            ))}
          </div>
        </div>
      </div>
    </div>
  )
}
