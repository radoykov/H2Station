import Link from "next/link"

// ── Types ─────────────────────────────────────────────────────────────────────

type Severity = "CRITICAL" | "WARNING" | "INFO"
type AlertStatus = "ACTIVE" | "ACKNOWLEDGED" | "RESOLVED"

type Alert = {
  id: string
  severity: Severity
  stationId: string
  message: string
  timestamp: string
  status: AlertStatus
}

// ── Mock data ─────────────────────────────────────────────────────────────────

const alerts: Alert[] = [
  { id: "ALT-001", severity: "CRITICAL", stationId: "sofia-hq",       message: "Pressure sensor P3 reading 12% above safe threshold",      timestamp: "2026-06-06 09:42", status: "ACTIVE"       },
  { id: "ALT-002", severity: "CRITICAL", stationId: "munich-south",   message: "H₂ storage level critically low — below 5% capacity",     timestamp: "2026-06-06 08:17", status: "ACTIVE"       },
  { id: "ALT-003", severity: "WARNING",  stationId: "berlin-n3",      message: "Cooling system temperature exceeded 35°C — check coolant",  timestamp: "2026-06-06 07:55", status: "ACKNOWLEDGED" },
  { id: "ALT-004", severity: "WARNING",  stationId: "paris-ouest",    message: "Scheduled maintenance overdue by 14 days",                  timestamp: "2026-06-06 06:30", status: "ACTIVE"       },
  { id: "ALT-005", severity: "WARNING",  stationId: "warsaw-expo",    message: "Dispenser nozzle D2 flow rate variance detected",          timestamp: "2026-06-06 05:12", status: "ACKNOWLEDGED" },
  { id: "ALT-006", severity: "INFO",     stationId: "london-euston",  message: "Network connectivity restored after 4-minute outage",      timestamp: "2026-06-06 04:48", status: "RESOLVED"     },
  { id: "ALT-007", severity: "WARNING",  stationId: "amsterdam-port", message: "Compressor efficiency dropped below 80% baseline",         timestamp: "2026-06-05 23:10", status: "ACKNOWLEDGED" },
  { id: "ALT-008", severity: "CRITICAL", stationId: "sao-paulo",      message: "Station offline — no heartbeat for 48 hours",              timestamp: "2026-06-05 18:00", status: "ACTIVE"       },
  { id: "ALT-009", severity: "INFO",     stationId: "tokyo-haneda",   message: "Firmware update v3.2.1 applied successfully",              timestamp: "2026-06-05 14:20", status: "RESOLVED"     },
  { id: "ALT-010", severity: "WARNING",  stationId: "madrid-norte",   message: "Emergency shutoff valve response time above spec",         timestamp: "2026-06-05 11:35", status: "ACTIVE"       },
  { id: "ALT-011", severity: "INFO",     stationId: "dubai-al-quoz",  message: "Scheduled H₂ purity test completed — 99.97% verified",    timestamp: "2026-06-05 09:00", status: "RESOLVED"     },
  { id: "ALT-012", severity: "WARNING",  stationId: "copenhagen-h",   message: "Station entering maintenance window — estimated 6 hr",     timestamp: "2026-06-05 06:00", status: "ACKNOWLEDGED" },
]

// ── Sub-components ────────────────────────────────────────────────────────────

function SeverityBadge({ severity }: { severity: Severity }) {
  const styles: Record<Severity, string> = {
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

function StatusBadge({ status }: { status: AlertStatus }) {
  const styles: Record<AlertStatus, string> = {
    ACTIVE:       "bg-red-50 text-red-700 border-red-200 dark:bg-red-500/20 dark:text-red-400 dark:border-red-500/30",
    ACKNOWLEDGED: "bg-amber-50 text-amber-700 border-amber-200 dark:bg-amber-500/20 dark:text-amber-400 dark:border-amber-500/30",
    RESOLVED:     "bg-emerald-50 text-emerald-700 border-emerald-200 dark:bg-emerald-500/20 dark:text-emerald-400 dark:border-emerald-500/30",
  }
  return (
    <span className={`inline-flex rounded border px-1.5 py-0.5 text-[9px] font-bold tracking-wider ${styles[status]}`}>
      {status}
    </span>
  )
}

// ── Page ──────────────────────────────────────────────────────────────────────

export default function AlertsPage() {
  const activeCount       = alerts.filter((a) => a.status === "ACTIVE").length
  const criticalCount     = alerts.filter((a) => a.severity === "CRITICAL").length

  return (
    <div className="p-6">
      {/* Header */}
      <div className="mb-6 flex items-center justify-between">
        <div>
          <h1 className="text-xl font-bold text-slate-900 dark:text-white">Alerts</h1>
          <p className="mt-1 text-sm text-slate-500 dark:text-white/50">
            {activeCount} active alerts — {criticalCount} critical
          </p>
        </div>
        <button className="rounded-lg border border-slate-200 bg-white px-4 py-2 text-sm font-medium text-slate-600 hover:bg-slate-100 hover:text-slate-900 transition-colors dark:border-white/10 dark:bg-white/5 dark:text-white/70 dark:hover:bg-white/10 dark:hover:text-white">
          Mark all read
        </button>
      </div>

      {/* Filter tabs */}
      <div className="mb-6 flex gap-1 rounded-lg border border-slate-200 bg-white p-1 w-fit shadow-sm dark:border-white/10 dark:bg-slate-900 dark:shadow-none">
        {(["All", "Critical", "Warning", "Info"] as const).map((tab, i) => (
          <button
            key={tab}
            className={[
              "rounded-md px-4 py-1.5 text-xs font-medium transition-colors",
              i === 0
                ? "bg-slate-100 text-slate-900 dark:bg-white/10 dark:text-white"
                : "text-slate-500 hover:text-slate-700 dark:text-white/50 dark:hover:text-white/80",
            ].join(" ")}
          >
            {tab}
          </button>
        ))}
      </div>

      {/* Alerts table */}
      <div className="rounded-xl border border-slate-200 bg-white shadow-sm overflow-hidden dark:border-white/10 dark:bg-slate-900 dark:shadow-none">
        <div className="overflow-x-auto">
          <table className="w-full text-sm">
            <thead>
              <tr className="border-b border-slate-200 bg-slate-50 dark:border-white/10 dark:bg-white/5">
                {["ID", "Severity", "Station", "Message", "Timestamp", "Status", "Actions"].map((h) => (
                  <th key={h} className="px-4 py-3 text-left text-[10px] font-semibold uppercase tracking-wider text-slate-400 dark:text-white/40">{h}</th>
                ))}
              </tr>
            </thead>
            <tbody className="divide-y divide-slate-100 dark:divide-white/5">
              {alerts.map((alert) => (
                <tr key={alert.id} className="hover:bg-slate-50 transition-colors dark:hover:bg-white/5">
                  <td className="px-4 py-3">
                    <span className="font-mono text-xs text-slate-500 dark:text-white/50">{alert.id}</span>
                  </td>
                  <td className="px-4 py-3">
                    <SeverityBadge severity={alert.severity} />
                  </td>
                  <td className="px-4 py-3">
                    <Link
                      href={`/admin/stations/${alert.stationId}`}
                      className="font-mono text-xs text-emerald-600 hover:text-emerald-700 transition-colors dark:text-emerald-400 dark:hover:text-emerald-300"
                    >
                      {alert.stationId}
                    </Link>
                  </td>
                  <td className="px-4 py-3 max-w-xs">
                    <p className="text-xs text-slate-600 leading-relaxed dark:text-white/70">{alert.message}</p>
                  </td>
                  <td className="px-4 py-3">
                    <span className="font-mono text-xs text-slate-400 dark:text-white/40">{alert.timestamp}</span>
                  </td>
                  <td className="px-4 py-3">
                    <StatusBadge status={alert.status} />
                  </td>
                  <td className="px-4 py-3">
                    <div className="flex gap-1.5">
                      {alert.status === "ACTIVE" && (
                        <button className="rounded border border-amber-200 bg-amber-50 px-2.5 py-1 text-[10px] font-medium text-amber-700 hover:bg-amber-100 transition-colors dark:border-amber-500/30 dark:bg-amber-500/10 dark:text-amber-400 dark:hover:bg-amber-500/20">
                          Acknowledge
                        </button>
                      )}
                      {alert.status !== "RESOLVED" && (
                        <button className="rounded border border-emerald-200 bg-emerald-50 px-2.5 py-1 text-[10px] font-medium text-emerald-700 hover:bg-emerald-100 transition-colors dark:border-emerald-500/30 dark:bg-emerald-500/10 dark:text-emerald-400 dark:hover:bg-emerald-500/20">
                          Resolve
                        </button>
                      )}
                      {alert.status === "RESOLVED" && (
                        <span className="text-xs text-slate-300 dark:text-white/20">—</span>
                      )}
                    </div>
                  </td>
                </tr>
              ))}
            </tbody>
          </table>
        </div>
      </div>
    </div>
  )
}
