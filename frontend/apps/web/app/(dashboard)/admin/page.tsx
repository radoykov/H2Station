import Link from "next/link"
import { stations } from "@/app/stations/data"
import AdminStationsMap from "@/components/dashboard/admin-stations-map"

// ── Types ─────────────────────────────────────────────────────────────────────

type AlertSeverity = "CRITICAL" | "WARNING" | "INFO"
type AlertItem = {
  id: string
  severity: AlertSeverity
  stationId: string
  message: string
  timeAgo: string
}

// ── Mock data ─────────────────────────────────────────────────────────────────

const gridStations = stations.slice(0, 8)

const recentAlerts: AlertItem[] = [
  { id: "a1", severity: "CRITICAL", stationId: "sofia-hq",      message: "Pressure sensor P3 reading above threshold",  timeAgo: "2 min ago"  },
  { id: "a2", severity: "WARNING",  stationId: "berlin-n3",     message: "Cooling system temperature warning",           timeAgo: "18 min ago" },
  { id: "a3", severity: "WARNING",  stationId: "paris-ouest",   message: "Maintenance overdue by 14 days",               timeAgo: "1 hr ago"   },
  { id: "a4", severity: "WARNING",  stationId: "munich-south",  message: "H₂ level below 20%",                          timeAgo: "3 hr ago"   },
  { id: "a5", severity: "INFO",     stationId: "london-euston", message: "Network connectivity restored",                timeAgo: "6 hr ago"   },
]

// ── Sub-components ────────────────────────────────────────────────────────────

function StatCard({
  label,
  value,
  sub,
}: {
  label: string
  value: string
  sub: string
}) {
  return (
    <div className="rounded-xl border border-slate-200 bg-white p-5 shadow-sm dark:border-white/10 dark:bg-slate-900 dark:shadow-none">
      <p className="text-xs font-medium uppercase tracking-wider text-slate-400 dark:text-white/40">{label}</p>
      <p className="mt-2 text-3xl font-bold text-slate-900 dark:text-white">{value}</p>
      <p className="mt-1 text-xs text-slate-500 dark:text-white/50">{sub}</p>
    </div>
  )
}

function StatusDot({ status }: { status: string }) {
  const color =
    status === "active"      ? "bg-emerald-500" :
    status === "maintenance" ? "bg-amber-500"   :
                               "bg-red-500"
  return <span className={`inline-block h-2 w-2 rounded-full ${color}`} />
}

function H2Bar({ available, capacity }: { available: number; capacity: number }) {
  const pct = capacity > 0 ? Math.round((available / capacity) * 100) : 0
  const color =
    pct > 40 ? "bg-emerald-500" :
    pct > 20 ? "bg-amber-500"   :
               "bg-red-500"
  return (
    <div className="mt-2 h-1 w-full rounded-full bg-slate-200 dark:bg-white/10">
      <div className={`h-1 rounded-full ${color}`} style={{ width: `${pct}%` }} />
    </div>
  )
}

function SeverityBadge({ severity }: { severity: AlertSeverity }) {
  const styles: Record<AlertSeverity, string> = {
    CRITICAL: "bg-red-50 text-red-700 border-red-200 dark:bg-red-500/20 dark:text-red-400 dark:border-red-500/30",
    WARNING:  "bg-amber-50 text-amber-700 border-amber-200 dark:bg-amber-500/20 dark:text-amber-400 dark:border-amber-500/30",
    INFO:     "bg-blue-50 text-blue-700 border-blue-200 dark:bg-blue-500/20 dark:text-blue-400 dark:border-blue-500/30",
  }
  return (
    <span className={`inline-flex rounded border px-1.5 py-0.5 text-[9px] font-bold tracking-wider ${styles[severity]}`}>
      {severity}
    </span>
  )
}

// ── Page ──────────────────────────────────────────────────────────────────────

export default function AdminOverviewPage() {
  return (
    <div className="space-y-8 p-6">
      {/* Header */}
      <div>
        <h1 className="text-xl font-bold text-slate-900 dark:text-white">Network Overview</h1>
        <p className="mt-1 text-sm text-slate-500 dark:text-white/50">Real-time status across all stations</p>
      </div>

      {/* Stats row */}
      <div className="grid grid-cols-2 gap-4 lg:grid-cols-4">
        <StatCard label="Total Stations"   value="16"         sub="+2 this month" />
        <StatCard label="Active Now"       value="13"         sub="81% of network" />
        <StatCard label="Alerts Today"     value="3"          sub="1 critical" />
        <StatCard label="H₂ Dispensed"    value="8,247 kg"   sub="Today" />
      </div>

      {/* Network map */}
      <AdminStationsMap />

      {/* Content grid */}
      <div className="grid gap-6 lg:grid-cols-3">
        {/* Station status mini-grid */}
        <div className="lg:col-span-2">
          <h2 className="mb-4 text-sm font-semibold text-slate-700 dark:text-white/80">Station Status</h2>
          <div className="grid grid-cols-2 gap-3 sm:grid-cols-4">
            {gridStations.map((s) => {
              const pct = s.dailyCapacity > 0
                ? Math.round((s.h2Available / s.dailyCapacity) * 100)
                : 0
              return (
                <Link
                  key={s.id}
                  href={`/admin/stations/${s.id}`}
                  className="rounded-xl border border-slate-200 bg-white p-3 shadow-sm hover:bg-slate-50 hover:border-emerald-500/40 transition-colors cursor-pointer block dark:border-white/10 dark:bg-slate-900 dark:shadow-none dark:hover:bg-white/5 dark:hover:border-emerald-500/30"
                >
                  <div className="flex items-start justify-between gap-1">
                    <span className="rounded bg-slate-100 px-1.5 py-0.5 font-mono text-[9px] text-slate-600 dark:bg-white/10 dark:text-white/70">
                      {s.id.toUpperCase().slice(0, 10)}
                    </span>
                    <StatusDot status={s.status} />
                  </div>
                  <p className="mt-2 text-xs font-medium text-slate-900 dark:text-white">{s.city}</p>
                  <p className="text-[10px] text-slate-400 dark:text-white/40">{pct}% H₂ fill</p>
                  <H2Bar available={s.h2Available} capacity={s.dailyCapacity} />
                </Link>
              )
            })}
          </div>
        </div>

        {/* Recent alerts feed */}
        <div>
          <h2 className="mb-4 text-sm font-semibold text-slate-700 dark:text-white/80">Recent Alerts</h2>
          <div className="space-y-2">
            {recentAlerts.map((alert) => (
              <div
                key={alert.id}
                className="rounded-xl border border-slate-200 bg-white p-3 shadow-sm dark:border-white/10 dark:bg-slate-900 dark:shadow-none"
              >
                <div className="flex items-center justify-between gap-2">
                  <SeverityBadge severity={alert.severity} />
                  <span className="text-[10px] text-slate-400 dark:text-white/30">{alert.timeAgo}</span>
                </div>
                <p className="mt-1.5 font-mono text-[10px] text-emerald-600 dark:text-emerald-400">{alert.stationId}</p>
                <p className="mt-0.5 text-xs text-slate-600 leading-relaxed dark:text-white/60">{alert.message}</p>
              </div>
            ))}
          </div>
        </div>
      </div>
    </div>
  )
}
