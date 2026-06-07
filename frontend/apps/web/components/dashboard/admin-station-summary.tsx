import type { ReactNode } from "react"
import type { Station } from "@/app/stations/data"

// ── Per-station maintenance history (mock) ──────────────────────────────────────
// Generated deterministically from the station so each page shows a consistent
// service log. Matches the project's existing mock-data style.

type MaintenanceKind = "Scheduled" | "Repair" | "Inspection" | "Calibration"

interface MaintenanceRecord {
  date: string
  kind: MaintenanceKind
  component: string
  summary: string
  technician: string
}

const TECHS = ["M. Ivanov", "L. Schmidt", "A. Dubois", "K. Tanaka", "R. Silva", "F. Müller"]
const COMPONENTS = ["Compressor", "Pressure Sensor", "Cooling System", "Dispenser 2", "H₂ Stack", "Coolant Loop"]
const KINDS: MaintenanceKind[] = ["Scheduled", "Calibration", "Inspection", "Repair"]
const SUMMARIES = [
  "Routine service completed — all parameters within spec.",
  "Sensor recalibrated against reference gauge RG-400.",
  "Annual safety inspection passed, certificate logged.",
  "Replaced worn intake valve seats, load test passed.",
  "Coolant circuit flushed, flow restored to nominal.",
  "Firmware updated and self-test verified.",
]

// Simple string hash → deterministic pseudo-random seed per station.
function seedFrom(id: string): number {
  let h = 0
  for (let i = 0; i < id.length; i++) h = (h * 31 + id.charCodeAt(i)) >>> 0
  return h
}

function buildHistory(station: Station): MaintenanceRecord[] {
  const seed = seedFrom(station.id)
  const last = new Date(station.lastMaintenance)
  const count = 5
  return Array.from({ length: count }, (_, i) => {
    const r = (seed + i * 7919) % 997
    const d = new Date(last)
    d.setDate(d.getDate() - i * (28 + (r % 21))) // ~monthly cadence
    return {
      date: d.toISOString().slice(0, 10),
      kind: KINDS[(r + i) % KINDS.length]!,
      component: COMPONENTS[(r + i * 3) % COMPONENTS.length]!,
      summary: SUMMARIES[(r + i * 5) % SUMMARIES.length]!,
      technician: TECHS[(r + i * 2) % TECHS.length]!,
    }
  })
}

const KIND_BADGE: Record<MaintenanceKind, string> = {
  Scheduled:   "bg-emerald-50 text-emerald-700 border-emerald-200 dark:bg-emerald-500/15 dark:text-emerald-400 dark:border-emerald-500/30",
  Repair:      "bg-red-50 text-red-700 border-red-200 dark:bg-red-500/15 dark:text-red-400 dark:border-red-500/30",
  Inspection:  "bg-blue-50 text-blue-700 border-blue-200 dark:bg-blue-500/15 dark:text-blue-400 dark:border-blue-500/30",
  Calibration: "bg-amber-50 text-amber-700 border-amber-200 dark:bg-amber-500/15 dark:text-amber-400 dark:border-amber-500/30",
}

// ── Property row ────────────────────────────────────────────────────────────────

function Prop({ label, value }: { label: string; value: ReactNode }) {
  return (
    <div className="flex flex-col gap-0.5 border-b border-slate-100 pb-2.5 last:border-0 last:pb-0 dark:border-white/5">
      <span className="text-[10px] font-medium uppercase tracking-wider text-slate-400 dark:text-white/40">{label}</span>
      <span className="text-sm text-slate-700 dark:text-white/80">{value}</span>
    </div>
  )
}

// ── Component ───────────────────────────────────────────────────────────────────

export default function AdminStationSummary({ station }: { station: Station }) {
  const history = buildHistory(station)

  return (
    <div className="grid gap-6 px-6 lg:grid-cols-3">
      {/* Station properties */}
      <div className="rounded-xl border border-slate-200 bg-white p-5 shadow-sm dark:border-white/10 dark:bg-slate-900 dark:shadow-none">
        <h2 className="mb-4 text-sm font-semibold text-slate-700 dark:text-white/80">Station Properties</h2>
        <div className="space-y-2.5">
          <Prop label="Station ID" value={<span className="font-mono">{station.stationId}</span>} />
          <Prop label="Location" value={`${station.city}, ${station.country}`} />
          <Prop label="Address" value={station.address} />
          <Prop label="Coordinates" value={<span className="font-mono text-xs">{station.coordinates[0].toFixed(4)}, {station.coordinates[1].toFixed(4)}</span>} />
          <Prop label="Pressure" value={station.pressure} />
          <Prop label="Dispensers" value={`${station.dispensers} nozzles`} />
          <Prop label="Protocols" value={station.protocols.join(", ")} />
          <Prop label="Open Hours" value={station.openHours} />
          <Prop label="Daily Capacity" value={`${station.dailyCapacity} kg`} />
          <Prop label="Price" value={`€${station.pricePerKg.toFixed(2)} / kg`} />
          <Prop label="Last Maintenance" value={station.lastMaintenance} />
          <Prop label="Phone" value={<a href={`tel:${station.phone}`} className="text-emerald-600 hover:text-emerald-700 dark:text-emerald-400 dark:hover:text-emerald-300">{station.phone}</a>} />
        </div>
      </div>

      {/* Maintenance history */}
      <div className="lg:col-span-2 rounded-xl border border-slate-200 bg-white p-5 shadow-sm dark:border-white/10 dark:bg-slate-900 dark:shadow-none">
        <div className="mb-4 flex items-center justify-between">
          <h2 className="text-sm font-semibold text-slate-700 dark:text-white/80">Maintenance History</h2>
          <span className="text-[11px] text-slate-400 dark:text-white/30">Last {history.length} service records</span>
        </div>
        <div className="space-y-3">
          {history.map((rec, i) => (
            <div
              key={i}
              className="flex flex-col gap-2 rounded-lg border border-slate-200 bg-slate-50 p-3 sm:flex-row sm:items-center dark:border-white/5 dark:bg-slate-800/40"
            >
              <div className="flex items-center gap-3 sm:w-44 sm:flex-shrink-0">
                <span className="font-mono text-xs text-slate-500 dark:text-white/50">{rec.date}</span>
                <span className={`inline-flex rounded border px-1.5 py-0.5 text-[9px] font-bold tracking-wider ${KIND_BADGE[rec.kind]}`}>
                  {rec.kind.toUpperCase()}
                </span>
              </div>
              <div className="min-w-0 flex-1">
                <p className="text-xs font-medium text-slate-700 dark:text-white/80">{rec.component}</p>
                <p className="text-xs leading-relaxed text-slate-500 dark:text-white/50">{rec.summary}</p>
              </div>
              <span className="text-[11px] text-slate-400 sm:flex-shrink-0 dark:text-white/30">{rec.technician}</span>
            </div>
          ))}
        </div>
      </div>
    </div>
  )
}
