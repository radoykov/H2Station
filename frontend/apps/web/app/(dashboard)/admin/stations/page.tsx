import Link from "next/link"
import { stations, Station } from "@/app/stations/data"

// ── Helpers ───────────────────────────────────────────────────────────────────

const countryFlags: Record<string, string> = {
  Bulgaria:       "🇧🇬",
  Germany:        "🇩🇪",
  France:         "🇫🇷",
  "United Kingdom": "🇬🇧",
  Netherlands:    "🇳🇱",
  Denmark:        "🇩🇰",
  Spain:          "🇪🇸",
  Poland:         "🇵🇱",
  "United States": "🇺🇸",
  Japan:          "🇯🇵",
  Brazil:         "🇧🇷",
  UAE:            "🇦🇪",
  Singapore:      "🇸🇬",
  Australia:      "🇦🇺",
}

const lastSeenMap: Record<string, string> = {
  "sofia-hq":       "2 min ago",
  "berlin-n3":      "5 min ago",
  "paris-ouest":    "1 min ago",
  "london-euston":  "8 min ago",
  "amsterdam-port": "3 min ago",
  "munich-south":   "12 min ago",
  "copenhagen-h":   "4 hr ago",
  "madrid-norte":   "7 min ago",
  "warsaw-expo":    "15 min ago",
  "new-york-jfk":   "2 min ago",
  "los-angeles":    "4 min ago",
  "tokyo-haneda":   "1 min ago",
  "sao-paulo":      "2 days ago",
  "dubai-al-quoz":  "6 min ago",
  "singapore-tuas": "9 min ago",
  "sydney-west":    "18 min ago",
}

const dispensersMap: Record<string, number> = {
  "sofia-hq":       4,
  "berlin-n3":      3,
  "paris-ouest":    3,
  "london-euston":  3,
  "amsterdam-port": 2,
  "munich-south":   2,
  "copenhagen-h":   2,
  "madrid-norte":   3,
  "warsaw-expo":    2,
  "new-york-jfk":   6,
  "los-angeles":    5,
  "tokyo-haneda":   6,
  "sao-paulo":      1,
  "dubai-al-quoz":  4,
  "singapore-tuas": 3,
  "sydney-west":    2,
}

const uptimeMap: Record<string, number> = {
  "sofia-hq":       99.2,
  "berlin-n3":      98.7,
  "paris-ouest":    99.5,
  "london-euston":  97.8,
  "amsterdam-port": 99.1,
  "munich-south":   96.4,
  "copenhagen-h":   72.3,
  "madrid-norte":   98.9,
  "warsaw-expo":    97.2,
  "new-york-jfk":   99.8,
  "los-angeles":    99.3,
  "tokyo-haneda":   99.9,
  "sao-paulo":      41.0,
  "dubai-al-quoz":  98.5,
  "singapore-tuas": 99.0,
  "sydney-west":    97.6,
}

function StatusBadge({ status }: { status: Station["status"] }) {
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

function H2Bar({ available, capacity }: { available: number; capacity: number }) {
  const pct = capacity > 0 ? Math.round((available / capacity) * 100) : 0
  const color =
    pct > 40 ? "bg-emerald-500" :
    pct > 20 ? "bg-amber-500"   :
               "bg-red-500"
  return (
    <div className="flex items-center gap-2">
      <div className="h-1.5 w-20 rounded-full bg-slate-200 dark:bg-white/10">
        <div className={`h-1.5 rounded-full ${color}`} style={{ width: `${pct}%` }} />
      </div>
      <span className="text-xs text-slate-500 dark:text-white/50">{available} kg</span>
    </div>
  )
}

// ── Page ──────────────────────────────────────────────────────────────────────

export default function StationsPage() {
  return (
    <div className="p-6">
      {/* Header */}
      <div className="mb-6 flex items-center justify-between">
        <div>
          <h1 className="text-xl font-bold text-slate-900 dark:text-white">All Stations</h1>
          <p className="mt-1 text-sm text-slate-500 dark:text-white/50">Manage and monitor all network stations</p>
        </div>
        <button className="rounded-lg bg-emerald-500 px-4 py-2 text-sm font-medium text-white hover:bg-emerald-400 transition-colors">
          + Add Station
        </button>
      </div>

      {/* Table */}
      <div className="rounded-xl border border-slate-200 bg-white shadow-sm overflow-hidden dark:border-white/10 dark:bg-slate-900 dark:shadow-none">
        <div className="overflow-x-auto">
          <table className="w-full text-sm">
            <thead>
              <tr className="border-b border-slate-200 bg-slate-50 dark:border-white/10 dark:bg-white/5">
                {["ID", "Station", "Country", "Status", "H₂ Available", "Dispensers", "Uptime", "Last Seen", "Actions"].map((h) => (
                  <th key={h} className="px-4 py-3 text-left text-[10px] font-semibold uppercase tracking-wider text-slate-400 dark:text-white/40">{h}</th>
                ))}
              </tr>
            </thead>
            <tbody className="divide-y divide-slate-100 dark:divide-white/5">
              {stations.map((station) => {
                const flag    = countryFlags[station.country] ?? "🏳"
                const uptime  = uptimeMap[station.id] ?? 0
                const lastSeen = lastSeenMap[station.id] ?? "Unknown"
                const dispensers = dispensersMap[station.id] ?? 0
                return (
                  <tr key={station.id} className="hover:bg-slate-50 transition-colors dark:hover:bg-white/5">
                    {/* ID */}
                    <td className="px-4 py-3">
                      <span className="rounded bg-slate-100 px-2 py-0.5 font-mono text-[10px] text-slate-600 dark:bg-white/10 dark:text-white/70">
                        {station.id.toUpperCase()}
                      </span>
                    </td>
                    {/* Name + City */}
                    <td className="px-4 py-3">
                      <p className="font-medium text-slate-900 dark:text-white">{station.name}</p>
                      <p className="text-xs text-slate-400 dark:text-white/40">{station.city}</p>
                    </td>
                    {/* Country */}
                    <td className="px-4 py-3 text-slate-600 dark:text-white/60">
                      {flag} {station.country}
                    </td>
                    {/* Status */}
                    <td className="px-4 py-3">
                      <StatusBadge status={station.status} />
                    </td>
                    {/* H2 */}
                    <td className="px-4 py-3">
                      <H2Bar available={station.h2Available} capacity={station.dailyCapacity} />
                    </td>
                    {/* Dispensers */}
                    <td className="px-4 py-3 text-slate-600 dark:text-white/60">{dispensers}</td>
                    {/* Uptime */}
                    <td className="px-4 py-3">
                      <span className={uptime >= 95 ? "text-emerald-600 dark:text-emerald-400" : uptime >= 80 ? "text-amber-600 dark:text-amber-400" : "text-red-600 dark:text-red-400"}>
                        {uptime.toFixed(1)}%
                      </span>
                    </td>
                    {/* Last Seen */}
                    <td className="px-4 py-3 text-slate-400 text-xs dark:text-white/40">{lastSeen}</td>
                    {/* Actions */}
                    <td className="px-4 py-3">
                      <Link
                        href={`/admin/stations/${station.id}`}
                        className="rounded-md border border-slate-200 bg-white px-3 py-1.5 text-xs font-medium text-slate-600 hover:bg-slate-100 hover:text-slate-900 transition-colors dark:border-white/10 dark:bg-white/5 dark:text-white/70 dark:hover:bg-white/10 dark:hover:text-white"
                      >
                        View
                      </Link>
                    </td>
                  </tr>
                )
              })}
            </tbody>
          </table>
        </div>

        {/* Pagination footer */}
        <div className="flex items-center justify-between border-t border-slate-200 px-4 py-3 dark:border-white/10">
          <span className="text-xs text-slate-400 dark:text-white/40">Showing 1–16 of 16</span>
          <div className="flex gap-1">
            <button className="rounded border border-slate-200 px-3 py-1 text-xs text-slate-400 hover:bg-slate-100 transition-colors dark:border-white/10 dark:text-white/40 dark:hover:bg-white/5" disabled>
              Previous
            </button>
            <button className="rounded border border-emerald-200 bg-emerald-50 px-3 py-1 text-xs text-emerald-700 dark:border-white/10 dark:bg-emerald-500/20 dark:text-emerald-400">
              1
            </button>
            <button className="rounded border border-slate-200 px-3 py-1 text-xs text-slate-400 hover:bg-slate-100 transition-colors dark:border-white/10 dark:text-white/40 dark:hover:bg-white/5" disabled>
              Next
            </button>
          </div>
        </div>
      </div>
    </div>
  )
}
