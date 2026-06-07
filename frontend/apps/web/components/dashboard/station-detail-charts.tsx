"use client"

import { useState } from "react"
import { useTheme } from "next-themes"
import Link from "next/link"
import {
  AreaChart,
  Area,
  LineChart,
  Line,
  PieChart,
  Pie,
  Cell,
  XAxis,
  YAxis,
  CartesianGrid,
  Tooltip,
  ResponsiveContainer,
  ReferenceLine,
  Legend,
} from "recharts"
import { Station } from "@/app/stations/data"

// ── Types ──────────────────────────────────────────────────────────────────────

type Tab = "overview" | "production" | "energy" | "errors"

type FaultSeverity = "CRITICAL" | "WARNING" | "INFO"
type FaultStatus   = "OPEN" | "IN PROGRESS" | "RESOLVED"

interface Fault {
  id: string
  severity: FaultSeverity
  component: string
  description: string
  rootCause: string
  resolutionSteps: string[]
  maintenanceNotes: string
  opened: string
  status: FaultStatus
}

// Shared chart axis/grid colors that read on both light and dark backgrounds.
const GRID_STROKE = "rgba(148,163,184,0.2)"
const AXIS_TICK = "#64748b"

// ── Mock data ──────────────────────────────────────────────────────────────────

// 24-hour production data
const hours = Array.from({ length: 24 }, (_, i) => `${String(i).padStart(2, "0")}:00`)

function makeH2Rate(h: number): number {
  // Base ~11 kg/h with peaks at 08, 12, 18
  const base = 11
  const peak8  = Math.exp(-((h - 8)  ** 2) / 4) * 7
  const peak12 = Math.exp(-((h - 12) ** 2) / 3) * 5
  const peak18 = Math.exp(-((h - 18) ** 2) / 4) * 6
  return Math.max(8, Math.min(18, base + peak8 + peak12 + peak18 + (Math.random() * 1.4 - 0.7)))
}

const h2ProductionData = hours.map((time, i) => {
  const h2 = parseFloat(makeH2Rate(i).toFixed(2))
  return {
    time,
    h2,
    o2: parseFloat((h2 * 8).toFixed(2)),
    water: parseFloat((h2 * 9).toFixed(2)),
  }
})

const powerData = hours.map((time, i) => {
  const base = 85
  const demand =
    Math.exp(-((i - 8)  ** 2) / 5) * 55 +
    Math.exp(-((i - 12) ** 2) / 4) * 40 +
    Math.exp(-((i - 18) ** 2) / 5) * 50
  return {
    time,
    kw: parseFloat(Math.min(140, Math.max(85, base + demand + (Math.random() * 6 - 3))).toFixed(1)),
  }
})

const efficiencyData = hours.map((time) => ({
  time,
  efficiency: parseFloat((49 + Math.random() * 3 - 1.5).toFixed(2)),
}))

const energyMix = [
  { name: "Solar",  value: 38, color: "#f59e0b" },
  { name: "Wind",   value: 41, color: "#06b6d4" },
  { name: "Hydro",  value: 15, color: "#3b82f6" },
  { name: "Grid",   value: 6,  color: "#6b7280" },
]

const sensorReadings = [
  { label: "Pressure",       value: "700 bar",    ok: true  },
  { label: "Temperature",    value: "18.4°C",     ok: true  },
  { label: "Flow Rate",      value: "3.2 kg/min", ok: true  },
  { label: "H₂ Purity",     value: "99.97%",     ok: true  },
  { label: "Compressor",     value: "RUNNING",    ok: true  },
  { label: "Stack Voltage",  value: "1.87 V/cell",ok: true  },
  { label: "Stack Current",  value: "420 A",      ok: true  },
]

const recentEvents = [
  { id: "e1", time: "09:42", msg: "Dispensing session — 4.2 kg delivered to vehicle BG-123" },
  { id: "e2", time: "09:18", msg: "Pressure check passed — all sensors nominal" },
  { id: "e3", time: "08:55", msg: "Cooling cycle initiated" },
  { id: "e4", time: "08:30", msg: "H₂ purity sample: 99.97% — within spec" },
  { id: "e5", time: "07:22", msg: "Dispenser 2 session start" },
  { id: "e6", time: "06:50", msg: "Compressor stage 2 activated" },
  { id: "e7", time: "06:14", msg: "Temperature spike detected — auto-corrected" },
  { id: "e8", time: "00:00", msg: "Daily calibration complete" },
]

const faults: Fault[] = [
  {
    id: "FLT-001",
    severity: "CRITICAL",
    component: "Pressure Sensor",
    description: "Sensor P3 reporting 12% above nominal threshold — potential calibration drift or hardware fault.",
    rootCause: "Calibration drift on pressure transducer P3 after 6,000 operating hours without recalibration.",
    resolutionSteps: [
      "Isolate sensor P3 from the live circuit via bypass valve BV-07.",
      "Perform in-situ recalibration using reference gauge RG-400.",
      "If drift exceeds ±2%, replace transducer P3 (part no. PT-380-HX).",
      "Restore sensor to circuit and verify reading within ±0.5% of nominal.",
      "Log calibration certificate in maintenance system.",
    ],
    maintenanceNotes: "P3 last calibrated 2025-12-01. Calibration interval is 6 months per ISO 10012. Schedule preventive replacement at next planned shutdown.",
    opened: "2026-06-06 09:42",
    status: "IN PROGRESS",
  },
  {
    id: "FLT-002",
    severity: "WARNING",
    component: "Cooling System",
    description: "Coolant loop temperature peaked at 38°C during peak dispensing period — threshold is 35°C.",
    rootCause: "Partial blockage in cooling circuit heat exchanger HX-02 reducing flow by ~18%.",
    resolutionSteps: [
      "Schedule partial shutdown during off-peak hours (02:00–04:00).",
      "Flush coolant circuit with de-ionised water using pump P-COOL-01.",
      "Inspect and clean heat exchanger HX-02 fins.",
      "Verify coolant flow rate returns to nominal 24 L/min.",
      "Monitor temperature for 24 hours post-maintenance.",
    ],
    maintenanceNotes: "Coolant system last flushed 2025-09-15. Recommend quarterly inspection of HX-02 given high ambient dust loading at this site.",
    opened: "2026-06-05 14:30",
    status: "OPEN",
  },
  {
    id: "FLT-003",
    severity: "WARNING",
    component: "Compressor",
    description: "Compressor load factor averaging 88% over last 48 hours — recommend scheduled maintenance.",
    rootCause: "Worn intake valve seats on compressor stage 2 reducing volumetric efficiency.",
    resolutionSteps: [
      "Reduce dispensing throughput by 15% to lower compressor load below 80%.",
      "Order replacement intake valve kit (part no. CV-2200-KIT).",
      "Schedule valve replacement during next planned maintenance window.",
      "Perform post-replacement load test to confirm efficiency recovery.",
    ],
    maintenanceNotes: "Compressor operating hours: 14,200 h. Valve kit replacement interval is 12,000 h per manufacturer specification — overdue.",
    opened: "2026-06-04 22:00",
    status: "OPEN",
  },
  {
    id: "FLT-004",
    severity: "WARNING",
    component: "H₂ Sensor",
    description: "Ambient H₂ leak sensor H2S-02 failed self-test — reading may be unreliable.",
    rootCause: "Electrochemical cell in H2S-02 has reached end-of-life (~3 year service life).",
    resolutionSteps: [
      "Tag H2S-02 as 'under investigation' in SCADA system.",
      "Deploy portable H₂ detector in affected zone as interim measure.",
      "Order replacement sensor (part no. H2S-EC-04B).",
      "Replace sensor and perform 24-hour burn-in verification.",
      "Update sensor replacement log.",
    ],
    maintenanceNotes: "H2S-02 installed 2023-03-10. Expected service life 36 months. Replacement is overdue by ~3 months.",
    opened: "2026-06-03 08:15",
    status: "IN PROGRESS",
  },
  {
    id: "FLT-005",
    severity: "INFO",
    component: "Network",
    description: "Telemetry uplink experienced 4-minute dropout at 03:17 — data gap logged.",
    rootCause: "ISP-level network interruption affecting site uplink — no equipment fault.",
    resolutionSteps: [
      "Confirm ISP incident log matches observed dropout window.",
      "Verify no data loss in local buffer — all readings stored locally.",
      "Check backup 4G modem fallback configuration is active.",
    ],
    maintenanceNotes: "Third telemetry dropout this month. Consider upgrading to dual-SIM LTE failover module.",
    opened: "2026-06-03 03:21",
    status: "RESOLVED",
  },
  {
    id: "FLT-006",
    severity: "INFO",
    component: "Power Supply",
    description: "Grid voltage dip to 207 V for 8 seconds at 11:45 — UPS intervened successfully.",
    rootCause: "External grid transient event — UPS operated as designed.",
    resolutionSteps: [
      "Verify UPS battery state-of-charge returned to 100% after event.",
      "Review grid power quality log for patterns of repeated dips.",
      "No corrective action required if isolated event.",
    ],
    maintenanceNotes: "UPS batteries last tested 2025-11-20. Annual battery capacity test due. Schedule in next maintenance window.",
    opened: "2026-06-01 11:50",
    status: "RESOLVED",
  },
]

// ── Custom tooltip ─────────────────────────────────────────────────────────────

interface TooltipPayloadItem {
  name: string
  value: number
  color?: string
}

function ChartTooltip({
  active,
  payload,
  label,
  unit,
}: {
  active?: boolean
  payload?: TooltipPayloadItem[]
  label?: string
  unit?: string
}) {
  if (!active || !payload?.length) return null
  return (
    <div className="rounded-lg border border-slate-200 bg-white p-3 text-sm shadow-xl dark:border-white/10 dark:bg-slate-800">
      <p className="mb-1 text-xs font-medium text-slate-500 dark:text-white/50">{label}</p>
      {payload.map((p, i) => (
        <p key={i} className="font-medium" style={{ color: p.color ?? "#059669" }}>
          {p.value} {unit}
        </p>
      ))}
    </div>
  )
}

// ── Sub-components ─────────────────────────────────────────────────────────────

function StatusBadge({ status }: { status: Station["status"] }) {
  const styles = {
    active:      "bg-emerald-50 text-emerald-700 border-emerald-200 dark:bg-emerald-500/20 dark:text-emerald-400 dark:border-emerald-500/30",
    maintenance: "bg-amber-50 text-amber-700 border-amber-200 dark:bg-amber-500/20 dark:text-amber-400 dark:border-amber-500/30",
    offline:     "bg-red-50 text-red-700 border-red-200 dark:bg-red-500/20 dark:text-red-400 dark:border-red-500/30",
  }
  const labels = { active: "Active", maintenance: "Maintenance", offline: "Offline" }
  return (
    <span className={`inline-flex rounded border px-2 py-0.5 text-[10px] font-semibold uppercase tracking-wide ${styles[status]}`}>
      {labels[status]}
    </span>
  )
}

function SeverityBadge({ severity }: { severity: FaultSeverity }) {
  const styles: Record<FaultSeverity, string> = {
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

function FaultStatusBadge({ status }: { status: FaultStatus }) {
  const styles: Record<FaultStatus, string> = {
    "OPEN":        "bg-red-50 text-red-700 border-red-200 dark:bg-red-500/10 dark:text-red-400 dark:border-red-500/20",
    "IN PROGRESS": "bg-blue-50 text-blue-700 border-blue-200 dark:bg-blue-500/10 dark:text-blue-400 dark:border-blue-500/20",
    "RESOLVED":    "bg-emerald-50 text-emerald-700 border-emerald-200 dark:bg-emerald-500/10 dark:text-emerald-400 dark:border-emerald-500/20",
  }
  return (
    <span className={`inline-flex rounded border px-1.5 py-0.5 text-[9px] font-bold tracking-wider ${styles[status]}`}>
      {status}
    </span>
  )
}

function StatPill({ label, value }: { label: string; value: string }) {
  return (
    <div className="flex-1 rounded-xl border border-slate-200 bg-slate-50 px-5 py-4 text-center dark:border-white/10 dark:bg-slate-800/60">
      <p className="text-lg font-bold text-slate-900 dark:text-white">{value}</p>
      <p className="mt-0.5 text-xs text-slate-400 dark:text-white/40">{label}</p>
    </div>
  )
}

// ── Tab: Overview ──────────────────────────────────────────────────────────────

function OverviewTab({ station }: { station: Station }) {
  const h2Pct = station.dailyCapacity > 0
    ? Math.round((station.h2Available / station.dailyCapacity) * 100)
    : 0
  const dispensed = Math.round(station.dailyCapacity * 0.74)

  return (
    <div className="space-y-6">
      {/* KPI row */}
      <div className="grid grid-cols-1 gap-4 sm:grid-cols-3">
        <div className="rounded-xl border border-slate-200 bg-white p-5 shadow-sm dark:border-white/10 dark:bg-slate-900 dark:shadow-none">
          <p className="text-xs font-medium uppercase tracking-wider text-slate-400 dark:text-white/40">H₂ Available</p>
          <p className="mt-2 text-3xl font-bold text-slate-900 dark:text-white">
            {station.h2Available} <span className="text-lg font-normal text-slate-400 dark:text-white/40">kg</span>
          </p>
          <div className="mt-3 h-1.5 w-full rounded-full bg-slate-200 dark:bg-white/10">
            <div
              className={`h-1.5 rounded-full transition-all ${h2Pct > 40 ? "bg-emerald-500" : h2Pct > 20 ? "bg-amber-500" : "bg-red-500"}`}
              style={{ width: `${h2Pct}%` }}
            />
          </div>
          <p className="mt-1 text-xs text-slate-400 dark:text-white/30">{h2Pct}% of daily capacity</p>
        </div>

        <div className="rounded-xl border border-slate-200 bg-white p-5 shadow-sm dark:border-white/10 dark:bg-slate-900 dark:shadow-none">
          <p className="text-xs font-medium uppercase tracking-wider text-slate-400 dark:text-white/40">Today&apos;s Dispensing</p>
          <p className="mt-2 text-3xl font-bold text-slate-900 dark:text-white">
            {dispensed} <span className="text-lg font-normal text-slate-400 dark:text-white/40">kg</span>
          </p>
          <p className="mt-1 text-xs text-slate-400 dark:text-white/30">74% of daily capacity</p>
        </div>

        <div className="rounded-xl border border-slate-200 bg-white p-5 shadow-sm dark:border-white/10 dark:bg-slate-900 dark:shadow-none">
          <p className="text-xs font-medium uppercase tracking-wider text-slate-400 dark:text-white/40">Uptime</p>
          <p className="mt-2 text-3xl font-bold text-emerald-600 dark:text-emerald-400">99.7<span className="text-lg font-normal text-slate-400 dark:text-white/40">%</span></p>
          <p className="mt-1 text-xs text-slate-400 dark:text-white/30">Last 30 days</p>
        </div>
      </div>

      {/* Two panels */}
      <div className="grid gap-6 lg:grid-cols-2">
        {/* Sensor readings */}
        <div className="rounded-xl border border-slate-200 bg-white p-5 shadow-sm dark:border-white/10 dark:bg-slate-900 dark:shadow-none">
          <h2 className="mb-4 text-sm font-semibold text-slate-700 dark:text-white/80">Sensor Readings</h2>
          <div className="space-y-3">
            {sensorReadings.map((s) => (
              <div
                key={s.label}
                className="flex items-center justify-between border-b border-slate-100 pb-3 last:border-0 last:pb-0 dark:border-white/5"
              >
                <span className="text-sm text-slate-600 dark:text-white/60">{s.label}</span>
                <div className="flex items-center gap-2">
                  <span className="font-mono text-sm font-medium text-slate-900 dark:text-white">{s.value}</span>
                  <span className={`text-xs ${s.ok ? "text-emerald-600 dark:text-emerald-400" : "text-red-600 dark:text-red-400"}`}>
                    {s.ok ? "✓" : "✗"}
                  </span>
                </div>
              </div>
            ))}
          </div>
        </div>

        {/* Recent events */}
        <div className="rounded-xl border border-slate-200 bg-white p-5 shadow-sm dark:border-white/10 dark:bg-slate-900 dark:shadow-none">
          <h2 className="mb-4 text-sm font-semibold text-slate-700 dark:text-white/80">Recent Events</h2>
          <div className="space-y-3">
            {recentEvents.map((ev) => (
              <div key={ev.id} className="flex items-start gap-3">
                <span className="mt-1.5 h-1.5 w-1.5 flex-shrink-0 rounded-full bg-emerald-500/70" />
                <p className="flex-1 min-w-0 text-xs leading-relaxed text-slate-600 dark:text-white/60">{ev.msg}</p>
                <span className="flex-shrink-0 font-mono text-[10px] text-slate-400 dark:text-white/30">{ev.time}</span>
              </div>
            ))}
          </div>
        </div>
      </div>
    </div>
  )
}

// ── Tab: Production ────────────────────────────────────────────────────────────

function ProductionTab() {
  return (
    <div className="space-y-6">
      {/* H2 Production Rate — full width */}
      <div className="rounded-xl border border-slate-200 bg-white p-5 shadow-sm dark:border-white/10 dark:bg-slate-900 dark:shadow-none">
        <h2 className="mb-1 text-sm font-semibold text-slate-700 dark:text-white/80">H₂ Production Rate</h2>
        <p className="mb-4 text-xs text-slate-400 dark:text-white/40">24-hour rolling — kg/h</p>
        <ResponsiveContainer width="100%" height={240}>
          <AreaChart data={h2ProductionData} margin={{ top: 4, right: 12, left: 0, bottom: 0 }}>
            <defs>
              <linearGradient id="h2Grad" x1="0" y1="0" x2="0" y2="1">
                <stop offset="5%"  stopColor="#10b981" stopOpacity={0.35} />
                <stop offset="95%" stopColor="#10b981" stopOpacity={0} />
              </linearGradient>
            </defs>
            <CartesianGrid strokeDasharray="3 3" stroke={GRID_STROKE} />
            <XAxis dataKey="time" tick={{ fill: AXIS_TICK, fontSize: 10 }} tickLine={false} axisLine={false} interval={3} />
            <YAxis tick={{ fill: AXIS_TICK, fontSize: 10 }} tickLine={false} axisLine={false} domain={[6, 20]} unit=" kg/h" width={60} />
            <Tooltip content={<ChartTooltip unit="kg/h" />} />
            <Area type="monotone" dataKey="h2" name="H₂ Rate" stroke="#10b981" strokeWidth={2} fill="url(#h2Grad)" dot={false} activeDot={{ r: 4, strokeWidth: 0 }} />
          </AreaChart>
        </ResponsiveContainer>
      </div>

      {/* O2 + Water — half/half */}
      <div className="grid gap-6 lg:grid-cols-2">
        {/* O2 Output */}
        <div className="rounded-xl border border-slate-200 bg-white p-5 shadow-sm dark:border-white/10 dark:bg-slate-900 dark:shadow-none">
          <h2 className="mb-1 text-sm font-semibold text-slate-700 dark:text-white/80">O₂ Output</h2>
          <p className="mb-4 text-xs text-slate-400 dark:text-white/40">Electrolysis byproduct — kg/h</p>
          <ResponsiveContainer width="100%" height={200}>
            <LineChart data={h2ProductionData} margin={{ top: 4, right: 12, left: 0, bottom: 0 }}>
              <CartesianGrid strokeDasharray="3 3" stroke={GRID_STROKE} />
              <XAxis dataKey="time" tick={{ fill: AXIS_TICK, fontSize: 10 }} tickLine={false} axisLine={false} interval={5} />
              <YAxis tick={{ fill: AXIS_TICK, fontSize: 10 }} tickLine={false} axisLine={false} domain={[60, 150]} unit=" kg/h" width={64} />
              <Tooltip content={<ChartTooltip unit="kg/h" />} />
              <Line type="monotone" dataKey="o2" name="O₂ Output" stroke="#06b6d4" strokeWidth={2} dot={false} activeDot={{ r: 4, strokeWidth: 0 }} />
            </LineChart>
          </ResponsiveContainer>
          <p className="mt-3 text-[10px] text-slate-400 dark:text-white/30">O₂ vented safely per ISO 15649</p>
        </div>

        {/* Water Consumption */}
        <div className="rounded-xl border border-slate-200 bg-white p-5 shadow-sm dark:border-white/10 dark:bg-slate-900 dark:shadow-none">
          <h2 className="mb-1 text-sm font-semibold text-slate-700 dark:text-white/80">Water Consumption</h2>
          <p className="mb-4 text-xs text-slate-400 dark:text-white/40">Purified water feed — L/h</p>
          <ResponsiveContainer width="100%" height={200}>
            <LineChart data={h2ProductionData} margin={{ top: 4, right: 12, left: 0, bottom: 0 }}>
              <CartesianGrid strokeDasharray="3 3" stroke={GRID_STROKE} />
              <XAxis dataKey="time" tick={{ fill: AXIS_TICK, fontSize: 10 }} tickLine={false} axisLine={false} interval={5} />
              <YAxis tick={{ fill: AXIS_TICK, fontSize: 10 }} tickLine={false} axisLine={false} domain={[60, 170]} unit=" L/h" width={60} />
              <Tooltip content={<ChartTooltip unit="L/h" />} />
              <Line type="monotone" dataKey="water" name="Water" stroke="#3b82f6" strokeWidth={2} dot={false} activeDot={{ r: 4, strokeWidth: 0 }} />
            </LineChart>
          </ResponsiveContainer>
        </div>
      </div>

      {/* Cumulative stats */}
      <div>
        <p className="mb-3 text-xs font-medium uppercase tracking-wider text-slate-400 dark:text-white/40">Cumulative production today</p>
        <div className="flex gap-4">
          <StatPill label="H₂ produced" value="247 kg" />
          <StatPill label="O₂ released" value="1,976 kg" />
          <StatPill label="Water consumed" value="2,223 L" />
        </div>
      </div>
    </div>
  )
}

// ── Tab: Energy ────────────────────────────────────────────────────────────────

function EnergyTab() {
  const { resolvedTheme } = useTheme()
  const isDark = resolvedTheme !== "light"

  return (
    <div className="space-y-6">
      {/* Power Consumption — full width */}
      <div className="rounded-xl border border-slate-200 bg-white p-5 shadow-sm dark:border-white/10 dark:bg-slate-900 dark:shadow-none">
        <h2 className="mb-1 text-sm font-semibold text-slate-700 dark:text-white/80">Power Consumption</h2>
        <p className="mb-4 text-xs text-slate-400 dark:text-white/40">24-hour rolling — kW</p>
        <ResponsiveContainer width="100%" height={240}>
          <AreaChart data={powerData} margin={{ top: 4, right: 12, left: 0, bottom: 0 }}>
            <defs>
              <linearGradient id="powerGrad" x1="0" y1="0" x2="0" y2="1">
                <stop offset="5%"  stopColor="#f59e0b" stopOpacity={0.35} />
                <stop offset="95%" stopColor="#f59e0b" stopOpacity={0} />
              </linearGradient>
            </defs>
            <CartesianGrid strokeDasharray="3 3" stroke={GRID_STROKE} />
            <XAxis dataKey="time" tick={{ fill: AXIS_TICK, fontSize: 10 }} tickLine={false} axisLine={false} interval={3} />
            <YAxis tick={{ fill: AXIS_TICK, fontSize: 10 }} tickLine={false} axisLine={false} domain={[70, 150]} unit=" kW" width={54} />
            <Tooltip content={<ChartTooltip unit="kW" />} />
            <Area type="monotone" dataKey="kw" name="Power" stroke="#f59e0b" strokeWidth={2} fill="url(#powerGrad)" dot={false} activeDot={{ r: 4, strokeWidth: 0 }} />
          </AreaChart>
        </ResponsiveContainer>
      </div>

      {/* Energy mix + Stack efficiency */}
      <div className="grid gap-6 lg:grid-cols-2">
        {/* Donut chart */}
        <div className="rounded-xl border border-slate-200 bg-white p-5 shadow-sm dark:border-white/10 dark:bg-slate-900 dark:shadow-none">
          <h2 className="mb-1 text-sm font-semibold text-slate-700 dark:text-white/80">Energy Source Mix</h2>
          <p className="mb-2 text-xs text-slate-400 dark:text-white/40">Today</p>
          <ResponsiveContainer width="100%" height={220}>
            <PieChart>
              <Pie data={energyMix} cx="50%" cy="50%" innerRadius={60} outerRadius={85} paddingAngle={3} dataKey="value">
                {energyMix.map((entry, index) => (
                  <Cell key={`cell-${index}`} fill={entry.color} />
                ))}
              </Pie>
              <Tooltip
                formatter={(value) => [`${value}%`]}
                contentStyle={{
                  background: isDark ? "#1e293b" : "#ffffff",
                  border: isDark ? "1px solid rgba(255,255,255,0.1)" : "1px solid rgba(0,0,0,0.1)",
                  borderRadius: "8px",
                  color: isDark ? "#fff" : "#0f172a",
                  fontSize: "12px",
                }}
              />
              <Legend formatter={(value) => (<span style={{ color: isDark ? "#94a3b8" : "#475569", fontSize: 11 }}>{value}</span>)} />
            </PieChart>
          </ResponsiveContainer>
        </div>

        {/* Stack efficiency */}
        <div className="rounded-xl border border-slate-200 bg-white p-5 shadow-sm dark:border-white/10 dark:bg-slate-900 dark:shadow-none">
          <h2 className="mb-1 text-sm font-semibold text-slate-700 dark:text-white/80">Stack Efficiency</h2>
          <p className="mb-4 text-xs text-slate-400 dark:text-white/40">kWh per kg of H₂</p>
          <ResponsiveContainer width="100%" height={220}>
            <LineChart data={efficiencyData} margin={{ top: 4, right: 12, left: 0, bottom: 0 }}>
              <CartesianGrid strokeDasharray="3 3" stroke={GRID_STROKE} />
              <XAxis dataKey="time" tick={{ fill: AXIS_TICK, fontSize: 10 }} tickLine={false} axisLine={false} interval={5} />
              <YAxis tick={{ fill: AXIS_TICK, fontSize: 10 }} tickLine={false} axisLine={false} domain={[44, 56]} unit=" kWh/kg" width={68} />
              <Tooltip content={<ChartTooltip unit="kWh/kg" />} />
              <ReferenceLine y={47} stroke="#10b981" strokeDasharray="4 4" strokeOpacity={0.6} label={{ value: "Target 47", fill: "#059669", fontSize: 10, position: "insideTopRight" }} />
              <Line type="monotone" dataKey="efficiency" name="Efficiency" stroke="#10b981" strokeWidth={2} dot={false} activeDot={{ r: 4, strokeWidth: 0 }} />
            </LineChart>
          </ResponsiveContainer>
        </div>
      </div>

      {/* Energy summary */}
      <div>
        <p className="mb-3 text-xs font-medium uppercase tracking-wider text-slate-400 dark:text-white/40">Energy summary today</p>
        <div className="flex flex-wrap gap-4">
          <StatPill label="Total consumed" value="12,847 kWh" />
          <StatPill label="Renewable fraction" value="94%" />
          <StatPill label="Cost today" value="€1,284" />
          <StatPill label="CO₂ avoided" value="4.2 t" />
        </div>
      </div>
    </div>
  )
}

// ── Tab: Errors ────────────────────────────────────────────────────────────────

function ErrorsTab() {
  const [expanded, setExpanded] = useState<string | null>(null)

  function toggle(id: string) {
    setExpanded((prev) => (prev === id ? null : id))
  }

  return (
    <div className="space-y-8">
      {/* Open faults table */}
      <div>
        <div className="mb-4 flex items-center justify-between">
          <h2 className="text-sm font-semibold text-slate-700 dark:text-white/80">Open Faults</h2>
          <div className="flex gap-2">
            <span className="rounded-full border border-red-200 bg-red-50 px-3 py-0.5 text-[10px] font-medium text-red-700 dark:border-red-500/20 dark:bg-red-500/5 dark:text-red-400">
              {faults.filter((f) => f.status === "OPEN").length} OPEN
            </span>
            <span className="rounded-full border border-blue-200 bg-blue-50 px-3 py-0.5 text-[10px] font-medium text-blue-700 dark:border-blue-500/20 dark:bg-blue-500/5 dark:text-blue-400">
              {faults.filter((f) => f.status === "IN PROGRESS").length} IN PROGRESS
            </span>
            <span className="rounded-full border border-emerald-200 bg-emerald-50 px-3 py-0.5 text-[10px] font-medium text-emerald-700 dark:border-emerald-500/20 dark:bg-emerald-500/5 dark:text-emerald-400">
              {faults.filter((f) => f.status === "RESOLVED").length} RESOLVED
            </span>
          </div>
        </div>

        <div className="rounded-xl border border-slate-200 bg-white shadow-sm overflow-hidden dark:border-white/10 dark:bg-slate-900 dark:shadow-none">
          <div className="overflow-x-auto">
            <table className="w-full text-sm">
              <thead>
                <tr className="border-b border-slate-200 bg-slate-50 dark:border-white/10 dark:bg-white/5">
                  {["Fault ID", "Severity", "Component", "Description", "Root Cause", "Opened", "Status", "Actions"].map((h) => (
                    <th
                      key={h}
                      className="px-4 py-3 text-left text-[10px] font-semibold uppercase tracking-wider text-slate-400 whitespace-nowrap dark:text-white/40"
                    >
                      {h}
                    </th>
                  ))}
                </tr>
              </thead>
              <tbody className="divide-y divide-slate-100 dark:divide-white/5">
                {faults.map((fault) => (
                  <>
                    <tr
                      key={fault.id}
                      className="cursor-pointer hover:bg-slate-50 transition-colors dark:hover:bg-white/5"
                      onClick={() => toggle(fault.id)}
                    >
                      <td className="px-4 py-3">
                        <span className="font-mono text-xs text-slate-600 dark:text-white/60">{fault.id}</span>
                      </td>
                      <td className="px-4 py-3">
                        <SeverityBadge severity={fault.severity} />
                      </td>
                      <td className="px-4 py-3">
                        <span className="text-xs font-medium text-slate-700 whitespace-nowrap dark:text-white/80">{fault.component}</span>
                      </td>
                      <td className="px-4 py-3 max-w-[180px]">
                        <p className="text-xs text-slate-500 leading-relaxed line-clamp-2 dark:text-white/50">{fault.description}</p>
                      </td>
                      <td className="px-4 py-3 max-w-[160px]">
                        <p className="text-xs text-slate-400 leading-relaxed line-clamp-1 dark:text-white/40">{fault.rootCause}</p>
                      </td>
                      <td className="px-4 py-3">
                        <span className="font-mono text-[10px] text-slate-400 whitespace-nowrap dark:text-white/40">{fault.opened}</span>
                      </td>
                      <td className="px-4 py-3">
                        <FaultStatusBadge status={fault.status} />
                      </td>
                      <td className="px-4 py-3">
                        <div className="flex flex-col gap-1">
                          {fault.status !== "RESOLVED" && (
                            <button
                              className="rounded border border-blue-200 bg-blue-50 px-2 py-0.5 text-[10px] font-medium text-blue-700 hover:bg-blue-100 transition-colors whitespace-nowrap dark:border-blue-500/30 dark:bg-blue-500/10 dark:text-blue-400 dark:hover:bg-blue-500/20"
                              onClick={(e) => e.stopPropagation()}
                            >
                              Assign
                            </button>
                          )}
                          {fault.status !== "RESOLVED" && (
                            <button
                              className="rounded border border-emerald-200 bg-emerald-50 px-2 py-0.5 text-[10px] font-medium text-emerald-700 hover:bg-emerald-100 transition-colors whitespace-nowrap dark:border-emerald-500/30 dark:bg-emerald-500/10 dark:text-emerald-400 dark:hover:bg-emerald-500/20"
                              onClick={(e) => e.stopPropagation()}
                            >
                              Mark Resolved
                            </button>
                          )}
                          {fault.status === "RESOLVED" && (
                            <span className="text-[10px] text-slate-300 dark:text-white/20">—</span>
                          )}
                        </div>
                      </td>
                    </tr>

                    {/* Expanded detail row */}
                    {expanded === fault.id && (
                      <tr key={`${fault.id}-detail`} className="bg-slate-50 dark:bg-slate-800/50">
                        <td colSpan={8} className="px-6 py-5">
                          <div className="grid gap-6 lg:grid-cols-3">
                            {/* Full description */}
                            <div>
                              <p className="mb-2 text-[10px] font-semibold uppercase tracking-wider text-slate-400 dark:text-white/40">
                                Full Description
                              </p>
                              <p className="text-xs leading-relaxed text-slate-600 dark:text-white/70">{fault.description}</p>
                            </div>

                            {/* Root cause + steps */}
                            <div>
                              <p className="mb-2 text-[10px] font-semibold uppercase tracking-wider text-slate-400 dark:text-white/40">
                                Root Cause
                              </p>
                              <p className="mb-3 text-xs leading-relaxed text-slate-600 dark:text-white/70">{fault.rootCause}</p>
                              <p className="mb-2 text-[10px] font-semibold uppercase tracking-wider text-slate-400 dark:text-white/40">
                                Resolution Steps
                              </p>
                              <ol className="space-y-1.5 list-none">
                                {fault.resolutionSteps.map((step, i) => (
                                  <li key={i} className="flex items-start gap-2">
                                    <span className="mt-0.5 flex h-4 w-4 flex-shrink-0 items-center justify-center rounded-full bg-slate-200 text-[9px] font-bold text-slate-500 dark:bg-white/10 dark:text-white/50">
                                      {i + 1}
                                    </span>
                                    <span className="text-xs leading-relaxed text-slate-600 dark:text-white/60">{step}</span>
                                  </li>
                                ))}
                              </ol>
                            </div>

                            {/* Maintenance notes */}
                            <div>
                              <p className="mb-2 text-[10px] font-semibold uppercase tracking-wider text-slate-400 dark:text-white/40">
                                Maintenance Notes
                              </p>
                              <div className="rounded-lg border border-slate-200 bg-white p-3 dark:border-white/5 dark:bg-slate-900/60">
                                <p className="text-xs leading-relaxed text-slate-500 dark:text-white/50">{fault.maintenanceNotes}</p>
                              </div>
                            </div>
                          </div>
                        </td>
                      </tr>
                    )}
                  </>
                ))}
              </tbody>
            </table>
          </div>
        </div>
      </div>

      {/* Fault history — last 30 days */}
      <div>
        <h2 className="mb-4 text-sm font-semibold text-slate-700 dark:text-white/80">Fault History — Last 30 Days</h2>
        <div className="grid grid-cols-2 gap-4 sm:grid-cols-4">
          <div className="rounded-xl border border-slate-200 bg-white p-4 shadow-sm dark:border-white/10 dark:bg-slate-900 dark:shadow-none">
            <p className="text-2xl font-bold text-slate-900 dark:text-white">14</p>
            <p className="mt-0.5 text-xs text-slate-400 dark:text-white/40">Total faults</p>
          </div>
          <div className="rounded-xl border border-red-200 bg-red-50 p-4 dark:border-red-500/20 dark:bg-red-500/5">
            <p className="text-2xl font-bold text-red-700 dark:text-red-400">2</p>
            <p className="mt-0.5 text-xs text-slate-500 dark:text-white/40">Critical</p>
          </div>
          <div className="rounded-xl border border-amber-200 bg-amber-50 p-4 dark:border-amber-500/20 dark:bg-amber-500/5">
            <p className="text-2xl font-bold text-amber-700 dark:text-amber-400">9</p>
            <p className="mt-0.5 text-xs text-slate-500 dark:text-white/40">Warning</p>
          </div>
          <div className="rounded-xl border border-blue-200 bg-blue-50 p-4 dark:border-blue-500/20 dark:bg-blue-500/5">
            <p className="text-2xl font-bold text-blue-700 dark:text-blue-400">3</p>
            <p className="mt-0.5 text-xs text-slate-500 dark:text-white/40">Info</p>
          </div>
        </div>

        <div className="mt-4 grid grid-cols-2 gap-4">
          <div className="rounded-xl border border-slate-200 bg-white p-4 shadow-sm dark:border-white/10 dark:bg-slate-900 dark:shadow-none">
            <p className="text-sm font-medium text-slate-700 dark:text-white/80">Avg resolution time</p>
            <p className="mt-1 text-xl font-bold text-slate-900 dark:text-white">3.2 <span className="text-sm font-normal text-slate-400 dark:text-white/40">hours</span></p>
          </div>
          <div className="rounded-xl border border-slate-200 bg-white p-4 shadow-sm dark:border-white/10 dark:bg-slate-900 dark:shadow-none">
            <p className="text-sm font-medium text-slate-700 dark:text-white/80">Most common component</p>
            <p className="mt-1 text-sm font-bold text-amber-600 dark:text-amber-400">Cooling System</p>
            <p className="text-xs text-slate-400 dark:text-white/40">4 faults in last 30 days</p>
          </div>
        </div>
      </div>
    </div>
  )
}

// ── Main client component ──────────────────────────────────────────────────────

export default function StationDetailCharts({ station }: { station: Station }) {
  const [activeTab, setActiveTab] = useState<Tab>("overview")

  const tabs: { key: Tab; label: string }[] = [
    { key: "overview",   label: "Overview"   },
    { key: "production", label: "Production" },
    { key: "energy",     label: "Energy"     },
    { key: "errors",     label: "Errors"     },
  ]

  return (
    <div className="space-y-6 p-6">
      {/* Breadcrumb */}
      <nav className="flex items-center gap-2 text-xs text-slate-400 dark:text-white/40">
        <Link href="/admin" className="hover:text-slate-700 transition-colors dark:hover:text-white/70">
          Dashboard
        </Link>
        <span>/</span>
        <Link href="/admin/stations" className="hover:text-slate-700 transition-colors dark:hover:text-white/70">
          Stations
        </Link>
        <span>/</span>
        <span className="font-mono text-slate-600 dark:text-white/70">{station.stationId}</span>
      </nav>

      {/* Header */}
      <div className="flex flex-wrap items-start justify-between gap-4">
        <div>
          <div className="flex flex-wrap items-center gap-3">
            <h1 className="text-2xl font-bold text-slate-900 dark:text-white">{station.name}</h1>
            <span className="rounded bg-slate-100 px-2 py-0.5 font-mono text-xs text-slate-600 dark:bg-white/10 dark:text-white/60">
              {station.stationId}
            </span>
            <StatusBadge status={station.status} />
            <span className="text-xs text-slate-400 dark:text-white/30">Last seen 2 min ago</span>
          </div>
          <p className="mt-1 text-sm text-slate-500 dark:text-white/50">{station.address}</p>
        </div>
        <div className="flex gap-2">
          <button className="rounded-lg border border-slate-200 bg-white px-4 py-2 text-sm font-medium text-slate-600 hover:bg-slate-100 hover:text-slate-900 transition-colors dark:border-white/10 dark:bg-white/5 dark:text-white/70 dark:hover:bg-white/10 dark:hover:text-white">
            Report Issue
          </button>
          <button className="rounded-lg bg-emerald-500 px-4 py-2 text-sm font-medium text-white hover:bg-emerald-400 transition-colors">
            Export Data
          </button>
        </div>
      </div>

      {/* Tab navigation */}
      <div className="flex gap-1 rounded-xl border border-slate-200 bg-slate-100 p-1 dark:border-white/10 dark:bg-slate-900/60">
        {tabs.map((tab) => (
          <button
            key={tab.key}
            onClick={() => setActiveTab(tab.key)}
            className={[
              "flex-1 rounded-lg px-4 py-2 text-sm font-medium transition-all",
              activeTab === tab.key
                ? "bg-white text-slate-900 shadow dark:bg-slate-700 dark:text-white"
                : "text-slate-500 hover:text-slate-700 dark:text-white/50 dark:hover:text-white/80",
            ].join(" ")}
          >
            {tab.label}
          </button>
        ))}
      </div>

      {/* Tab content */}
      {activeTab === "overview"   && <OverviewTab station={station} />}
      {activeTab === "production" && <ProductionTab />}
      {activeTab === "energy"     && <EnergyTab />}
      {activeTab === "errors"     && <ErrorsTab />}
    </div>
  )
}
