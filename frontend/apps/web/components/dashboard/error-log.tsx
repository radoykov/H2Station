"use client"

import { Fragment, useState } from "react"
import {
  BarChart,
  Bar,
  XAxis,
  YAxis,
  CartesianGrid,
  Tooltip,
  ResponsiveContainer,
  Legend,
} from "recharts"

// ── Types ──────────────────────────────────────────────────────────────────────

type FaultSeverity = "CRITICAL" | "WARNING" | "INFO" | "RESOLVED"
type FaultStatus   = "OPEN" | "IN PROGRESS" | "RESOLVED"

type Fault = {
  id: string
  severity: FaultSeverity
  component: string
  description: string
  opened: string
  status: FaultStatus
  rootCause: string
  resolutionSteps: string[]
  maintenanceNote: string
}

type TrendDay = {
  date: string
  critical: number
  warning: number
  info: number
}

type HistoryEntry = {
  date: string
  technician: string
  action: string
  duration: string
  result: "Pass" | "Fail"
}

type Props = {
  stationId: string
  stationName: string
}

// ── Seeded pseudo-random helpers ───────────────────────────────────────────────

function makeSeed(stationId: string): number {
  return stationId.split("").reduce((a, c) => a + c.charCodeAt(0), 0)
}

function seededRand(seed: number, index: number): number {
  // Simple LCG-style deterministic value in [0,1)
  const x = Math.sin(seed * 9301 + index * 49297 + 233) * 10000
  return x - Math.floor(x)
}

// ── Data generators ────────────────────────────────────────────────────────────

const FAULT_TEMPLATES: Omit<Fault, "id">[] = [
  {
    severity: "CRITICAL",
    component: "Stack B",
    description: "High pressure reading on Stack B — threshold exceeded by 14%",
    opened: "2026-06-06 09:42",
    status: "IN PROGRESS",
    rootCause:
      "Pressure relief valve PRV-02 shows intermittent sticking under high-load conditions, causing upstream pressure accumulation beyond the 720 bar safety threshold.",
    resolutionSteps: [
      "Isolate Stack B using manual shutoff valve SV-04",
      "Inspect PRV-02 for debris or seat wear",
      "Perform pressure bleed-down via maintenance port MP-3",
      "Replace PRV-02 seat assembly if wear is confirmed",
      "Restore system and validate pressure readings over 30-min window",
    ],
    maintenanceNote: "Last inspected: 2025-05-12 by Tech. M. Ivanov",
  },
  {
    severity: "CRITICAL",
    component: "Cooling Pump",
    description: "Cooling pump failure detected — loop flow rate at 0 L/min",
    opened: "2026-06-05 14:15",
    status: "OPEN",
    rootCause:
      "Primary cooling pump CP-1 has lost drive signal. Motor controller fault code 0x3A (overcurrent trip) logged at 14:12. Thermal protection engaged.",
    resolutionSteps: [
      "Confirm fault code 0x3A on pump controller display",
      "Check 3-phase supply at pump terminal block",
      "Reset motor controller thermal overload relay",
      "If pump fails to start, switch to backup pump CP-2",
      "Schedule CP-1 motor winding test within 24 hours",
    ],
    maintenanceNote: "Last inspected: 2025-04-28 by Tech. J. Novák",
  },
  {
    severity: "WARNING",
    component: "H₂ Purity Sensor",
    description: "H₂ purity dropping — 99.94% (minimum threshold: 99.95%)",
    opened: "2026-06-04 22:00",
    status: "OPEN",
    rootCause:
      "PSA purifier bed regeneration cycle appears shortened due to valve timing drift. Nitrogen bleed from bed B is carrying residual moisture into the product stream.",
    resolutionSteps: [
      "Force a manual regeneration cycle on PSA bed B",
      "Check regeneration valve RV-07 timing in SCADA",
      "Sample H₂ at product outlet for GC analysis",
      "Extend desiccant regeneration dwell time by 10%",
    ],
    maintenanceNote: "Last inspected: 2025-05-03 by Tech. M. Ivanov",
  },
  {
    severity: "WARNING",
    component: "Compressor",
    description: "Preventive maintenance overdue by 7 days — 2000-hr service interval reached",
    opened: "2026-06-03 08:15",
    status: "OPEN",
    rootCause:
      "Compressor unit C-1 reached its 2000-hour service milestone on 2026-05-30. Scheduled PM was deferred due to workload conflict. Valve packing and oil filter replacement pending.",
    resolutionSteps: [
      "Schedule 4-hour maintenance window with station operator",
      "Replace intake and discharge valve packing sets",
      "Change compressor oil and filter (OEM P/N: ARH-OIL-4L)",
      "Re-torque all manifold fittings to spec",
      "Log completion in CMMS and reset PM counter",
    ],
    maintenanceNote: "Last inspected: 2025-03-30 by Tech. A. Weber",
  },
  {
    severity: "WARNING",
    component: "Dispenser D2",
    description: "Nozzle D2 shows 5% variance in measured vs calculated delivery flow",
    opened: "2026-06-02 11:00",
    status: "IN PROGRESS",
    rootCause:
      "Mass flow meter MFM-D2 calibration has drifted. Likely cause: vibration-induced zero offset after last compressor overhaul. Customer impact: minor billing inaccuracy.",
    resolutionSteps: [
      "Put Dispenser D2 into maintenance mode via HMI",
      "Perform zero-flow calibration check on MFM-D2",
      "Compare with reference meter using certified calibration gas",
      "Upload corrected calibration coefficients via service interface",
      "Run 5 test dispenses and verify <0.5% variance",
    ],
    maintenanceNote: "Last inspected: 2025-05-08 by Tech. J. Novák",
  },
  {
    severity: "INFO",
    component: "System",
    description: "Software update available — firmware v2.4.1 ready to deploy",
    opened: "2026-06-01 06:00",
    status: "OPEN",
    rootCause:
      "ARH² firmware v2.4.1 released 2026-05-28 includes improvements to CAN bus polling rate and a fix for sporadic SCADA timeout errors under high dispensing load.",
    resolutionSteps: [
      "Download v2.4.1 package from ARH update portal",
      "Verify checksum against release manifest",
      "Schedule update during low-traffic window (02:00–04:00)",
      "Apply update via station update manager, allow 15 min for reboot",
    ],
    maintenanceNote: "Update release notes: ARH-FW-2024-REL-034",
  },
  {
    severity: "INFO",
    component: "Pressure Sensors",
    description: "Annual calibration recommended — 12-month interval approaching in 14 days",
    opened: "2026-05-23 08:00",
    status: "OPEN",
    rootCause:
      "ISO 19880-5 requires pressure transmitter calibration at 12-month intervals. Sensors PS-01 through PS-06 are due for traceable calibration by 2026-06-20.",
    resolutionSteps: [
      "Book certified calibration contractor (last used: Metrolab GmbH)",
      "Prepare calibration certificate template for each sensor",
      "Schedule 2-day window for on-site calibration",
      "Update calibration records in compliance database",
    ],
    maintenanceNote: "Regulatory requirement: ISO 19880-5 §8.3",
  },
  {
    severity: "RESOLVED",
    component: "Emergency Shutoff",
    description: "ESD relay R-12 intermittent contact — replaced under PM",
    opened: "2026-05-18 10:30",
    status: "RESOLVED",
    rootCause:
      "ESD relay R-12 exhibited 200ms contact bounce on test activation. Root cause: worn contact surfaces after ~50k cycles. Replaced with Finder 40.52 relay.",
    resolutionSteps: [
      "Replaced relay R-12 with OEM equivalent",
      "Tested ESD activation 10 times — all within spec",
      "Updated relay replacement log",
    ],
    maintenanceNote: "Resolved: 2026-05-18 by Tech. M. Ivanov — 45 min total",
  },
]

function generateFaults(seed: number): Fault[] {
  const stationIndex = (seed % 900) + 100 // e.g. 001..999
  const idxPad = String(stationIndex).padStart(3, "0")

  // Pick 5–7 faults based on seed
  const count = 5 + (seed % 3)
  const order = [0, 2, 3, 4, 5, 1, 6, 7] // reorder template pool by seed influence
  const picked = order.slice(0, count)

  return picked.map((templateIdx, i) => {
    const tpl = FAULT_TEMPLATES[templateIdx % FAULT_TEMPLATES.length]!
    const faultNum = String(i + 1).padStart(2, "0")
    // Vary the "opened" date slightly per station using seed
    const daysAgo = Math.floor(seededRand(seed, i * 7) * 5)
    const baseDate = new Date("2026-06-06")
    baseDate.setDate(baseDate.getDate() - daysAgo)
    const dateStr = baseDate.toISOString().slice(0, 10)
    const hourStr = String(6 + Math.floor(seededRand(seed, i * 3 + 1) * 16)).padStart(2, "0")
    const minStr = String(Math.floor(seededRand(seed, i * 3 + 2) * 60)).padStart(2, "0")

    return {
      ...tpl,
      id: `FLT-${idxPad}-${faultNum}`,
      opened: `${dateStr} ${hourStr}:${minStr}`,
    } satisfies Fault
  })
}

function generateTrend(seed: number): TrendDay[] {
  const days: TrendDay[] = []
  const now = new Date("2026-06-06")
  for (let i = 13; i >= 0; i--) {
    const d = new Date(now)
    d.setDate(d.getDate() - i)
    const label = d.toLocaleDateString("en-GB", { day: "2-digit", month: "short" }).replace(" ", " ")
    const critical = Math.floor(seededRand(seed, i * 11 + 1) * 2.5)
    const warning  = Math.floor(seededRand(seed, i * 11 + 2) * 3.5)
    const info     = Math.floor(seededRand(seed, i * 11 + 3) * 2)
    days.push({ date: label, critical, warning, info })
  }
  return days
}

const HISTORY: HistoryEntry[] = [
  { date: "2025-05-12", technician: "M. Ivanov",  action: "Routine inspection",         duration: "2 h",   result: "Pass" },
  { date: "2025-04-28", technician: "J. Novák",   action: "Cooling system service",      duration: "3.5 h", result: "Pass" },
  { date: "2025-04-10", technician: "M. Ivanov",  action: "Pressure sensor recal.",      duration: "1 h",   result: "Pass" },
  { date: "2025-03-22", technician: "A. Weber",   action: "Compressor overhaul",         duration: "6 h",   result: "Pass" },
  { date: "2025-03-05", technician: "J. Novák",   action: "H₂ purity adjustment",       duration: "1.5 h", result: "Pass" },
  { date: "2025-02-18", technician: "M. Ivanov",  action: "Annual certification",        duration: "4 h",   result: "Pass" },
]

// ── Badge components ───────────────────────────────────────────────────────────

function SeverityBadge({ severity }: { severity: FaultSeverity }) {
  const styles: Record<FaultSeverity, string> = {
    CRITICAL: "bg-red-50 text-red-700 border border-red-200 dark:bg-red-500/15 dark:text-red-400 dark:border-red-500/30",
    WARNING:  "bg-amber-50 text-amber-700 border border-amber-200 dark:bg-amber-500/15 dark:text-amber-400 dark:border-amber-500/30",
    INFO:     "bg-blue-50 text-blue-700 border border-blue-200 dark:bg-blue-500/15 dark:text-blue-400 dark:border-blue-500/30",
    RESOLVED: "bg-emerald-50 text-emerald-700 border border-emerald-200 dark:bg-emerald-500/15 dark:text-emerald-400 dark:border-emerald-500/30",
  }
  return (
    <span className={`inline-flex rounded px-1.5 py-0.5 text-[9px] font-bold tracking-wider ${styles[severity]}`}>
      {severity}
    </span>
  )
}

function StatusBadge({ status }: { status: FaultStatus }) {
  const styles: Record<FaultStatus, string> = {
    "OPEN":        "bg-red-50 text-red-700 border border-red-200 dark:bg-red-500/15 dark:text-red-400 dark:border-red-500/30",
    "IN PROGRESS": "bg-amber-50 text-amber-700 border border-amber-200 dark:bg-amber-500/15 dark:text-amber-400 dark:border-amber-500/30",
    "RESOLVED":    "bg-emerald-50 text-emerald-700 border border-emerald-200 dark:bg-emerald-500/15 dark:text-emerald-400 dark:border-emerald-500/30",
  }
  return (
    <span className={`inline-flex rounded px-1.5 py-0.5 text-[9px] font-bold tracking-wider ${styles[status]}`}>
      {status}
    </span>
  )
}

// ── Expanded fault detail ──────────────────────────────────────────────────────

function FaultDetail({ fault }: { fault: Fault }) {
  return (
    <tr>
      <td colSpan={7} className="px-0 py-0">
        <div className="bg-slate-50 border-t border-b border-slate-200 px-6 py-5 dark:bg-slate-800/50 dark:border-white/10">
          <div className="grid gap-6 md:grid-cols-3">
            {/* Root Cause */}
            <div className="md:col-span-1">
              <h4 className="mb-2 text-[10px] font-semibold uppercase tracking-wider text-slate-400 dark:text-white/40">
                Root Cause Analysis
              </h4>
              <p className="text-xs leading-relaxed text-slate-600 dark:text-white/70">{fault.rootCause}</p>
            </div>

            {/* Resolution Steps */}
            <div className="md:col-span-1">
              <h4 className="mb-2 text-[10px] font-semibold uppercase tracking-wider text-slate-400 dark:text-white/40">
                Resolution Steps
              </h4>
              <ol className="space-y-1">
                {fault.resolutionSteps.map((step, i) => (
                  <li key={i} className="flex gap-2 text-xs text-slate-600 dark:text-white/70">
                    <span className="flex-shrink-0 font-mono text-slate-400 dark:text-white/30">{i + 1}.</span>
                    <span className="leading-relaxed">{step}</span>
                  </li>
                ))}
              </ol>
            </div>

            {/* Notes + Actions */}
            <div className="md:col-span-1 flex flex-col justify-between gap-4">
              <div>
                <h4 className="mb-2 text-[10px] font-semibold uppercase tracking-wider text-slate-400 dark:text-white/40">
                  Maintenance Notes
                </h4>
                <p className="text-xs text-slate-500 dark:text-white/50">{fault.maintenanceNote}</p>
              </div>

              <div>
                <h4 className="mb-2 text-[10px] font-semibold uppercase tracking-wider text-slate-400 dark:text-white/40">
                  Assign to
                </h4>
                <div className="flex flex-wrap items-center gap-2">
                  <select className="flex-1 min-w-0 rounded border border-slate-200 bg-white px-2 py-1 text-xs text-slate-700 focus:outline-none focus:ring-1 focus:ring-emerald-500/40 dark:border-white/10 dark:bg-slate-900 dark:text-white/70">
                    <option value="">— Select technician —</option>
                    <option value="ivanov">M. Ivanov</option>
                    <option value="novak">J. Novák</option>
                    <option value="weber">A. Weber</option>
                  </select>
                  <button className="rounded border border-slate-200 bg-white px-3 py-1 text-xs font-medium text-slate-600 hover:bg-slate-100 hover:text-slate-900 transition-colors dark:border-white/10 dark:bg-white/5 dark:text-white/60 dark:hover:bg-white/10 dark:hover:text-white">
                    Save
                  </button>
                  <button className="rounded border border-emerald-200 bg-emerald-50 px-3 py-1 text-xs font-medium text-emerald-700 hover:bg-emerald-100 transition-colors dark:border-emerald-500/30 dark:bg-emerald-500/10 dark:text-emerald-400 dark:hover:bg-emerald-500/20">
                    Resolve
                  </button>
                </div>
              </div>
            </div>
          </div>
        </div>
      </td>
    </tr>
  )
}

// ── Chart tooltip ──────────────────────────────────────────────────────────────

function ChartTooltip({
  active,
  payload,
  label,
}: {
  active?: boolean
  payload?: Array<{ name: string; value: number; color: string }>
  label?: string
}) {
  if (!active || !payload?.length) return null
  return (
    <div className="rounded-lg border border-slate-200 bg-white px-3 py-2 text-xs shadow-xl dark:border-white/10 dark:bg-slate-800">
      <p className="mb-1 font-medium text-slate-600 dark:text-white/70">{label}</p>
      {payload.map((p) => (
        <p key={p.name} style={{ color: p.color }}>
          {p.name}: {p.value}
        </p>
      ))}
    </div>
  )
}

// ── Main component ─────────────────────────────────────────────────────────────

export function ErrorLog({ stationId, stationName }: Props) {
  const seed   = makeSeed(stationId)
  const faults = generateFaults(seed)
  const trend  = generateTrend(seed)

  const [expandedId, setExpandedId] = useState<string | null>(null)

  function toggleFault(id: string) {
    setExpandedId((prev) => (prev === id ? null : id))
  }

  // Health summary counts
  const criticalCount   = faults.filter((f) => f.severity === "CRITICAL").length
  const inProgressCount = faults.filter((f) => f.status === "IN PROGRESS").length
  const resolvedCount   = faults.filter((f) => f.status === "RESOLVED").length
  const openCount       = faults.filter((f) => f.status !== "RESOLVED").length

  const openPillColor =
    criticalCount > 0
      ? "border-red-200 bg-red-50 text-red-700 dark:border-red-500/30 dark:bg-red-500/10 dark:text-red-400"
      : openCount > 0
        ? "border-amber-200 bg-amber-50 text-amber-700 dark:border-amber-500/30 dark:bg-amber-500/10 dark:text-amber-400"
        : "border-emerald-200 bg-emerald-50 text-emerald-700 dark:border-emerald-500/30 dark:bg-emerald-500/10 dark:text-emerald-400"

  return (
    <div className="space-y-6" aria-label={`Error log for ${stationName}`}>
      {/* ── Section A: Health Summary Bar ─────────────────────────────────────── */}
      <div className="flex flex-wrap gap-3">
        <div className={`flex items-center gap-2 rounded-lg border px-4 py-2.5 ${openPillColor}`}>
          <span className="text-lg font-bold">{openCount}</span>
          <span className="text-xs opacity-70">Open Faults</span>
        </div>
        <div className="flex items-center gap-2 rounded-lg border border-red-200 bg-red-50 px-4 py-2.5 dark:border-red-500/30 dark:bg-red-500/10">
          <span className="text-lg font-bold text-red-700 dark:text-red-400">{criticalCount}</span>
          <span className="text-xs text-red-600/70 dark:text-red-400/70">Critical</span>
        </div>
        <div className="flex items-center gap-2 rounded-lg border border-amber-200 bg-amber-50 px-4 py-2.5 dark:border-amber-500/30 dark:bg-amber-500/10">
          <span className="text-lg font-bold text-amber-700 dark:text-amber-400">{inProgressCount}</span>
          <span className="text-xs text-amber-600/70 dark:text-amber-400/70">In Progress</span>
        </div>
        <div className="flex items-center gap-2 rounded-lg border border-emerald-200 bg-emerald-50 px-4 py-2.5 dark:border-emerald-500/30 dark:bg-emerald-500/10">
          <span className="text-lg font-bold text-emerald-700 dark:text-emerald-400">{resolvedCount}</span>
          <span className="text-xs text-emerald-600/70 dark:text-emerald-400/70">Resolved (30d)</span>
        </div>
      </div>

      {/* ── Section B: Active Fault Table ─────────────────────────────────────── */}
      <div>
        <h2 className="mb-3 text-sm font-semibold text-slate-700 dark:text-white/80">Active Faults</h2>
        <div className="overflow-hidden rounded-xl border border-slate-200 bg-white shadow-sm dark:border-white/10 dark:bg-slate-900 dark:shadow-none">
          <div className="overflow-x-auto">
            <table className="w-full text-sm">
              <thead>
                <tr className="border-b border-slate-200 bg-slate-50 dark:border-white/10 dark:bg-white/5">
                  {["Fault ID", "Severity", "Component", "Description", "Opened", "Status", "Actions"].map(
                    (col) => (
                      <th
                        key={col}
                        className="px-4 py-3 text-left text-[10px] font-semibold uppercase tracking-wider text-slate-400 dark:text-white/40"
                      >
                        {col}
                      </th>
                    )
                  )}
                </tr>
              </thead>
              <tbody className="divide-y divide-slate-100 dark:divide-white/5">
                {faults.map((fault) => (
                  <Fragment key={fault.id}>
                    <tr
                      onClick={() => toggleFault(fault.id)}
                      className="cursor-pointer transition-colors hover:bg-slate-50 dark:hover:bg-white/[0.03]"
                    >
                      <td className="px-4 py-3">
                        <span className="font-mono text-xs text-slate-500 dark:text-white/50">{fault.id}</span>
                      </td>
                      <td className="px-4 py-3">
                        <SeverityBadge severity={fault.severity} />
                      </td>
                      <td className="px-4 py-3">
                        <span className="text-xs font-medium text-slate-700 dark:text-white/80">{fault.component}</span>
                      </td>
                      <td className="px-4 py-3 max-w-[220px]">
                        <p className="text-xs leading-relaxed text-slate-500 line-clamp-2 dark:text-white/50">
                          {fault.description}
                        </p>
                      </td>
                      <td className="px-4 py-3 whitespace-nowrap">
                        <span className="font-mono text-[10px] text-slate-400 dark:text-white/40">{fault.opened}</span>
                      </td>
                      <td className="px-4 py-3">
                        <StatusBadge status={fault.status} />
                      </td>
                      <td className="px-4 py-3">
                        <div className="flex flex-col gap-1">
                          {fault.status === "OPEN" && (
                            <button
                              onClick={(e) => e.stopPropagation()}
                              className="rounded border border-blue-200 bg-blue-50 px-2 py-0.5 text-[10px] font-medium text-blue-700 hover:bg-blue-100 transition-colors whitespace-nowrap dark:border-blue-500/30 dark:bg-blue-500/10 dark:text-blue-400 dark:hover:bg-blue-500/20"
                            >
                              Start Work
                            </button>
                          )}
                          {fault.status !== "RESOLVED" && (
                            <button
                              onClick={(e) => e.stopPropagation()}
                              className="rounded border border-emerald-200 bg-emerald-50 px-2 py-0.5 text-[10px] font-medium text-emerald-700 hover:bg-emerald-100 transition-colors whitespace-nowrap dark:border-emerald-500/30 dark:bg-emerald-500/10 dark:text-emerald-400 dark:hover:bg-emerald-500/20"
                            >
                              Mark Resolved
                            </button>
                          )}
                        </div>
                      </td>
                    </tr>
                    {expandedId === fault.id && <FaultDetail fault={fault} />}
                  </Fragment>
                ))}
              </tbody>
            </table>
          </div>
        </div>
      </div>

      {/* ── Section C: Fault Trend Chart ──────────────────────────────────────── */}
      <div>
        <h2 className="mb-3 text-sm font-semibold text-slate-700 dark:text-white/80">Fault Trend — Last 14 Days</h2>
        <div className="rounded-xl border border-slate-200 bg-white p-5 shadow-sm dark:border-white/10 dark:bg-slate-900 dark:shadow-none">
          <ResponsiveContainer width="100%" height={160}>
            <BarChart data={trend} margin={{ top: 4, right: 4, left: -28, bottom: 0 }}>
              <CartesianGrid strokeDasharray="3 3" stroke="rgba(148,163,184,0.2)" />
              <XAxis
                dataKey="date"
                tick={{ fill: "#64748b", fontSize: 10 }}
                axisLine={false}
                tickLine={false}
              />
              <YAxis
                tick={{ fill: "#64748b", fontSize: 10 }}
                axisLine={false}
                tickLine={false}
                allowDecimals={false}
              />
              <Tooltip content={<ChartTooltip />} cursor={{ fill: "rgba(148,163,184,0.12)" }} />
              <Legend
                wrapperStyle={{ fontSize: "10px", color: "#64748b", paddingTop: "8px" }}
                iconSize={8}
              />
              <Bar dataKey="critical" name="Critical" stackId="a" fill="#ef4444" radius={[0, 0, 0, 0]} />
              <Bar dataKey="warning"  name="Warning"  stackId="a" fill="#f59e0b" radius={[0, 0, 0, 0]} />
              <Bar dataKey="info"     name="Info"     stackId="a" fill="#3b82f6" radius={[2, 2, 0, 0]} />
            </BarChart>
          </ResponsiveContainer>
        </div>
      </div>

      {/* ── Section D: Maintenance History ────────────────────────────────────── */}
      <div>
        <h2 className="mb-3 text-sm font-semibold text-slate-700 dark:text-white/80">Maintenance History</h2>
        <div className="overflow-hidden rounded-xl border border-slate-200 bg-white shadow-sm dark:border-white/10 dark:bg-slate-900 dark:shadow-none">
          <div className="overflow-x-auto">
            <table className="w-full text-sm">
              <thead>
                <tr className="border-b border-slate-200 bg-slate-50 dark:border-white/10 dark:bg-white/5">
                  {["Date", "Technician", "Action", "Duration", "Result"].map((col) => (
                    <th
                      key={col}
                      className="px-4 py-3 text-left text-[10px] font-semibold uppercase tracking-wider text-slate-400 dark:text-white/40"
                    >
                      {col}
                    </th>
                  ))}
                </tr>
              </thead>
              <tbody className="divide-y divide-slate-100 dark:divide-white/5">
                {HISTORY.map((entry, i) => (
                  <tr key={i} className="transition-colors hover:bg-slate-50 dark:hover:bg-white/[0.03]">
                    <td className="px-4 py-3">
                      <span className="font-mono text-xs text-slate-500 dark:text-white/50">{entry.date}</span>
                    </td>
                    <td className="px-4 py-3">
                      <span className="text-xs font-medium text-slate-600 dark:text-white/70">{entry.technician}</span>
                    </td>
                    <td className="px-4 py-3">
                      <span className="text-xs text-slate-600 dark:text-white/60">{entry.action}</span>
                    </td>
                    <td className="px-4 py-3">
                      <span className="text-xs text-slate-500 dark:text-white/50">{entry.duration}</span>
                    </td>
                    <td className="px-4 py-3">
                      <span
                        className={`inline-flex rounded px-1.5 py-0.5 text-[9px] font-bold tracking-wider ${
                          entry.result === "Pass"
                            ? "bg-emerald-50 text-emerald-700 border border-emerald-200 dark:bg-emerald-500/15 dark:text-emerald-400 dark:border-emerald-500/30"
                            : "bg-red-50 text-red-700 border border-red-200 dark:bg-red-500/15 dark:text-red-400 dark:border-red-500/30"
                        }`}
                      >
                        {entry.result}
                      </span>
                    </td>
                  </tr>
                ))}
              </tbody>
            </table>
          </div>
        </div>
      </div>

      {/* ── Section E: Quick Actions ──────────────────────────────────────────── */}
      <div className="flex flex-wrap gap-3">
        <button className="rounded-lg bg-emerald-500 px-5 py-2.5 text-sm font-medium text-white hover:bg-emerald-400 transition-colors">
          Create Work Order
        </button>
        <button className="rounded-lg border border-slate-200 bg-white px-5 py-2.5 text-sm font-medium text-slate-600 hover:bg-slate-100 hover:text-slate-900 transition-colors dark:border-white/10 dark:bg-white/5 dark:text-white/70 dark:hover:bg-white/10 dark:hover:text-white">
          Schedule Maintenance
        </button>
        <button className="rounded-lg border border-slate-200 bg-white px-5 py-2.5 text-sm font-medium text-slate-600 hover:bg-slate-100 hover:text-slate-900 transition-colors dark:border-white/10 dark:bg-white/5 dark:text-white/70 dark:hover:bg-white/10 dark:hover:text-white">
          Export Fault Report
        </button>
      </div>
    </div>
  )
}
