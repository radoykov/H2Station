"use client"

import {
  LineChart,
  Line,
  AreaChart,
  Area,
  BarChart,
  Bar,
  PieChart,
  Pie,
  Cell,
  XAxis,
  YAxis,
  CartesianGrid,
  Tooltip,
  Legend,
  ResponsiveContainer,
  ReferenceLine,
} from "recharts"
import { stations } from "@/app/stations/data"

// ── Data ────────────────────────────────────────────────────────────────────

const monthlyProduction = [
  { month: "Jan '24", h2: 42000 },
  { month: "Feb '24", h2: 38000 },
  { month: "Mar '24", h2: 51000 },
  { month: "Apr '24", h2: 58000 },
  { month: "May '24", h2: 63000 },
  { month: "Jun '24", h2: 59000 },
  { month: "Jul '24", h2: 55000 },
  { month: "Aug '24", h2: 57000 },
  { month: "Sep '24", h2: 68000 },
  { month: "Oct '24", h2: 74000 },
  { month: "Nov '24", h2: 79000 },
  { month: "Dec '24", h2: 85000 },
  { month: "Jan '25", h2: 91000 },
  { month: "Feb '25", h2: 88000 },
  { month: "Mar '25", h2: 97000 },
  { month: "Apr '25", h2: 103000 },
  { month: "May '25", h2: 112000 },
  { month: "Jun '25", h2: 118000 },
]

const energyMix = [
  { name: "Solar", value: 42, color: "#f59e0b" },
  { name: "Wind",  value: 35, color: "#06b6d4" },
  { name: "Hydro", value: 17, color: "#3b82f6" },
  { name: "Grid",  value: 6,  color: "#6b7280" },
]

const co2Comparison = [
  { fuel: "Diesel HGV",    co2: 2680 },
  { fuel: "Petrol Car",    co2: 1940 },
  { fuel: "CNG Bus",       co2: 1420 },
  { fuel: "Grid Electric", co2: 380  },
  { fuel: "ARH² H₂",      co2: 42   },
]

// Per-station production: dailyCapacity * 28 + deterministic variance
const stationProduction = stations
  .map((s) => {
    const seed = s.stationId.charCodeAt(s.stationId.length - 1)
    const variance = (seed % 10) * s.dailyCapacity * 0.04
    return {
      stationId: s.stationId,
      name: s.name,
      production: Math.round(s.dailyCapacity * 28 + variance),
      status: s.status,
    }
  })
  .sort((a, b) => b.production - a.production)

// Network efficiency trend — same 18 months
const efficiencyData = monthlyProduction.map((m, i) => ({
  month: m.month,
  arh2: parseFloat((58 - i * (11 / 17)).toFixed(1)),
  industry: 62,
}))

// ── Custom Tooltip ───────────────────────────────────────────────────────────

function CustomTooltip({
  active,
  payload,
  label,
  unit = "",
}: {
  active?: boolean
  payload?: Array<{ name: string; value: number; color: string }>
  label?: string
  unit?: string
}) {
  if (!active || !payload?.length) return null
  return (
    <div className="rounded-lg border border-white/10 bg-slate-800 px-3 py-2 text-sm text-white shadow-xl">
      {label && <p className="mb-1 font-medium text-slate-300">{label}</p>}
      {payload.map((p) => (
        <p key={p.name} style={{ color: p.color }}>
          {p.name}: <span className="font-semibold">{p.value.toLocaleString()}{unit}</span>
        </p>
      ))}
    </div>
  )
}

// ── KPI Card ─────────────────────────────────────────────────────────────────

function KpiCard({
  value,
  label,
  sub,
  trend,
}: {
  value: string
  label: string
  sub: string
  trend: string
}) {
  return (
    <div className="rounded-2xl border border-slate-200 bg-white p-6 dark:border-white/10 dark:bg-slate-900">
      <p className="mb-1 text-sm text-slate-500 dark:text-slate-400">{label}</p>
      <p className="text-4xl font-bold tracking-tight text-emerald-500">{value}</p>
      <p className="mt-1 text-xs text-slate-400 dark:text-slate-500">{sub}</p>
      <p className="mt-3 inline-flex items-center gap-1 rounded-full bg-emerald-50 px-2.5 py-0.5 text-xs font-medium text-emerald-700 dark:bg-emerald-500/10 dark:text-emerald-400">
        <span>↑</span>
        {trend}
      </p>
    </div>
  )
}

// ── Section heading ──────────────────────────────────────────────────────────

function SectionHeading({
  eyebrow,
  title,
  sub,
}: {
  eyebrow: string
  title: string
  sub?: string
}) {
  return (
    <div className="mb-8">
      <p className="mb-2 font-mono text-xs font-semibold uppercase tracking-widest text-emerald-500">
        {eyebrow}
      </p>
      <h2 className="text-2xl font-bold text-slate-900 dark:text-white">{title}</h2>
      {sub && <p className="mt-2 text-slate-500 dark:text-slate-400">{sub}</p>}
    </div>
  )
}

// ── Bar color by status ───────────────────────────────────────────────────────

function statusColor(status: string) {
  if (status === "active")      return "#10b981"
  if (status === "maintenance") return "#f59e0b"
  return "#ef4444"
}

// ── Green Score SVG arc ──────────────────────────────────────────────────────

function GreenScoreRing({ score }: { score: number }) {
  const r = 72
  const cx = 96
  const cy = 96
  const circumference = 2 * Math.PI * r
  const dash = (score / 100) * circumference

  return (
    <svg width={192} height={192} className="mx-auto">
      {/* Track */}
      <circle
        cx={cx} cy={cy} r={r}
        fill="none"
        stroke="rgba(255,255,255,0.1)"
        strokeWidth={10}
      />
      {/* Progress */}
      <circle
        cx={cx} cy={cy} r={r}
        fill="none"
        stroke="#10b981"
        strokeWidth={10}
        strokeLinecap="round"
        strokeDasharray={`${dash} ${circumference}`}
        transform={`rotate(-90 ${cx} ${cy})`}
        style={{ filter: "drop-shadow(0 0 8px #10b981aa)" }}
      />
      {/* Center text */}
      <text x={cx} y={cy - 8} textAnchor="middle" fill="white" fontSize={36} fontWeight="700">
        {score}
      </text>
      <text x={cx} y={cy + 16} textAnchor="middle" fill="#94a3b8" fontSize={13}>
        / 100
      </text>
    </svg>
  )
}

// ── Main component ────────────────────────────────────────────────────────────

export function NetworkStatsView() {
  const gridStroke = "rgba(148,163,184,0.15)"
  const axisColor  = "#94a3b8"

  return (
    <div className="bg-white dark:bg-slate-950">
      <div className="mx-auto max-w-7xl px-6 pt-28 pb-20">

        {/* ── Section 1: KPI row ────────────────────────────────────────────── */}
        <div className="mb-16">
          <SectionHeading
            eyebrow="Network overview"
            title="ARH² at a Glance"
            sub="Aggregate performance across all 16 stations worldwide."
          />
          <div className="grid grid-cols-1 gap-5 sm:grid-cols-2 lg:grid-cols-4">
            <KpiCard
              value="2.4M kg"
              label="Total H₂ Produced"
              sub="all time"
              trend="+12% this month"
            />
            <KpiCard
              value="8,640 t"
              label="CO₂ Avoided"
              sub="vs diesel equivalent"
              trend="+9.4% this month"
            />
            <KpiCard
              value="94.7%"
              label="Renewable Energy"
              sub="avg across network"
              trend="+1.2 pp this quarter"
            />
            <KpiCard
              value="21.6M L"
              label="Water Processed"
              sub="all time"
              trend="+11% this month"
            />
          </div>
        </div>

        {/* ── Section 2: Monthly production area chart ──────────────────────── */}
        <div className="mb-16 rounded-2xl border border-slate-200 bg-white p-8 dark:border-white/10 dark:bg-slate-900">
          <SectionHeading
            eyebrow="2024–2025"
            title="Monthly H₂ Production"
            sub="Network-wide green hydrogen output in kg per month."
          />
          <ResponsiveContainer width="100%" height={280}>
            <AreaChart data={monthlyProduction} margin={{ top: 4, right: 16, left: 16, bottom: 0 }}>
              <defs>
                <linearGradient id="h2Gradient" x1="0" y1="0" x2="0" y2="1">
                  <stop offset="0%"   stopColor="#10b981" stopOpacity={0.25} />
                  <stop offset="100%" stopColor="#10b981" stopOpacity={0.02} />
                </linearGradient>
              </defs>
              <CartesianGrid stroke={gridStroke} vertical={false} />
              <XAxis dataKey="month" tick={{ fill: axisColor, fontSize: 11 }} tickLine={false} axisLine={false} />
              <YAxis
                tick={{ fill: axisColor, fontSize: 11 }}
                tickLine={false}
                axisLine={false}
                tickFormatter={(v: number) => `${(v / 1000).toFixed(0)}k`}
              />
              <Tooltip content={<CustomTooltip unit=" kg" />} />
              <Area
                type="monotone"
                dataKey="h2"
                name="H₂ Produced"
                stroke="#10b981"
                strokeWidth={2.5}
                fill="url(#h2Gradient)"
                dot={false}
                activeDot={{ r: 5, fill: "#10b981", strokeWidth: 0 }}
              />
            </AreaChart>
          </ResponsiveContainer>
        </div>

        {/* ── Section 3: Energy mix + CO₂ comparison ───────────────────────── */}
        <div className="mb-16 grid grid-cols-1 gap-6 lg:grid-cols-2">

          {/* Energy Source Mix — Donut */}
          <div className="rounded-2xl border border-slate-200 bg-white p-8 dark:border-white/10 dark:bg-slate-900">
            <SectionHeading
              eyebrow="Electricity sources"
              title="Energy Source Mix"
              sub="Share of renewable vs grid power across all stations."
            />
            <div className="relative flex flex-col items-center">
              <ResponsiveContainer width="100%" height={220}>
                <PieChart>
                  <Pie
                    data={energyMix}
                    cx="50%"
                    cy="50%"
                    innerRadius={60}
                    outerRadius={100}
                    paddingAngle={3}
                    dataKey="value"
                    startAngle={90}
                    endAngle={-270}
                  >
                    {energyMix.map((entry) => (
                      <Cell key={entry.name} fill={entry.color} stroke="transparent" />
                    ))}
                  </Pie>
                  <Tooltip
                    formatter={(value) => [`${value}%`, ""]}
                    contentStyle={{
                      background: "#1e293b",
                      border: "1px solid rgba(255,255,255,0.1)",
                      borderRadius: "8px",
                      color: "#fff",
                      fontSize: "13px",
                    }}
                  />
                </PieChart>
              </ResponsiveContainer>
              {/* Center label — positioned over the donut hole */}
              <div className="pointer-events-none absolute top-1/2 left-1/2 -translate-x-1/2 -translate-y-1/2 text-center">
                <p className="text-xl font-bold text-emerald-500">94%</p>
                <p className="text-xs text-slate-500 dark:text-slate-400">Renewable</p>
              </div>
            </div>
            {/* Legend */}
            <div className="mt-4 flex flex-wrap justify-center gap-x-6 gap-y-2">
              {energyMix.map((e) => (
                <span key={e.name} className="flex items-center gap-1.5 text-xs text-slate-500 dark:text-slate-400">
                  <span className="h-2.5 w-2.5 rounded-full" style={{ background: e.color }} />
                  {e.name} — {e.value}%
                </span>
              ))}
            </div>
          </div>

          {/* CO₂ Comparison — horizontal bar */}
          <div className="rounded-2xl border border-slate-200 bg-white p-8 dark:border-white/10 dark:bg-slate-900">
            <SectionHeading
              eyebrow="Environmental impact"
              title="CO₂ vs Alternatives"
              sub="gCO₂/km equivalent — lower is better."
            />
            <ResponsiveContainer width="100%" height={260}>
              <BarChart
                data={co2Comparison}
                layout="vertical"
                margin={{ top: 0, right: 24, left: 0, bottom: 0 }}
              >
                <CartesianGrid stroke={gridStroke} horizontal={false} />
                <XAxis
                  type="number"
                  tick={{ fill: axisColor, fontSize: 11 }}
                  tickLine={false}
                  axisLine={false}
                  label={{ value: "gCO₂/km equivalent", position: "insideBottom", offset: -2, fill: axisColor, fontSize: 10 }}
                />
                <YAxis
                  type="category"
                  dataKey="fuel"
                  width={100}
                  tick={{ fill: axisColor, fontSize: 11 }}
                  tickLine={false}
                  axisLine={false}
                />
                <Tooltip content={<CustomTooltip unit=" gCO₂/km" />} />
                <Bar dataKey="co2" name="CO₂ intensity" radius={[0, 4, 4, 0]}>
                  {co2Comparison.map((entry) => (
                    <Cell
                      key={entry.fuel}
                      fill={entry.fuel === "ARH² H₂" ? "#10b981" : "#ef4444"}
                      fillOpacity={entry.fuel === "ARH² H₂" ? 1 : 0.65}
                    />
                  ))}
                </Bar>
              </BarChart>
            </ResponsiveContainer>
          </div>
        </div>

        {/* ── Section 4: Per-station production ────────────────────────────── */}
        <div className="mb-16 rounded-2xl border border-slate-200 bg-white p-8 dark:border-white/10 dark:bg-slate-900">
          <SectionHeading
            eyebrow="By location"
            title="Station Production Breakdown"
            sub="Estimated monthly H₂ output per station, sorted by volume."
          />
          <ResponsiveContainer width="100%" height={480}>
            <BarChart
              data={stationProduction}
              layout="vertical"
              margin={{ top: 0, right: 32, left: 24, bottom: 0 }}
            >
              <CartesianGrid stroke={gridStroke} horizontal={false} />
              <XAxis
                type="number"
                tick={{ fill: axisColor, fontSize: 11 }}
                tickLine={false}
                axisLine={false}
                tickFormatter={(v: number) => `${(v / 1000).toFixed(0)}k`}
              />
              <YAxis
                type="category"
                dataKey="stationId"
                width={96}
                tick={{ fill: axisColor, fontSize: 10 }}
                tickLine={false}
                axisLine={false}
              />
              <Tooltip
                formatter={(value) => [`${(value as number).toLocaleString()} kg`, "Monthly Production"]}
                labelFormatter={(label) => {
                  const id = String(label)
                  const s = stationProduction.find((x) => x.stationId === id)
                  return s ? `${s.name} (${id})` : id
                }}
                contentStyle={{
                  background: "#1e293b",
                  border: "1px solid rgba(255,255,255,0.1)",
                  borderRadius: "8px",
                  color: "#fff",
                  fontSize: "13px",
                }}
              />
              <Bar dataKey="production" radius={[0, 4, 4, 0]}>
                {stationProduction.map((s) => (
                  <Cell key={s.stationId} fill={statusColor(s.status)} fillOpacity={0.85} />
                ))}
              </Bar>
            </BarChart>
          </ResponsiveContainer>
          <div className="mt-4 flex flex-wrap gap-x-6 gap-y-1.5 justify-end">
            {[
              { label: "Active",      color: "#10b981" },
              { label: "Maintenance", color: "#f59e0b" },
              { label: "Offline",     color: "#ef4444" },
            ].map((l) => (
              <span key={l.label} className="flex items-center gap-1.5 text-xs text-slate-500 dark:text-slate-400">
                <span className="h-2.5 w-2.5 rounded-sm" style={{ background: l.color }} />
                {l.label}
              </span>
            ))}
          </div>
        </div>

        {/* ── Section 5: Network efficiency trend ──────────────────────────── */}
        <div className="mb-16 rounded-2xl border border-slate-200 bg-white p-8 dark:border-white/10 dark:bg-slate-900">
          <SectionHeading
            eyebrow="Operational efficiency"
            title="Network Efficiency — kWh per kg H₂"
            sub="ARH² continuously improving vs industry average. Lower is better."
          />
          <ResponsiveContainer width="100%" height={280}>
            <LineChart data={efficiencyData} margin={{ top: 4, right: 16, left: 16, bottom: 0 }}>
              <CartesianGrid stroke={gridStroke} vertical={false} />
              <XAxis dataKey="month" tick={{ fill: axisColor, fontSize: 11 }} tickLine={false} axisLine={false} />
              <YAxis
                domain={[40, 68]}
                tick={{ fill: axisColor, fontSize: 11 }}
                tickLine={false}
                axisLine={false}
                tickFormatter={(v: number) => `${v}`}
              />
              <Tooltip content={<CustomTooltip unit=" kWh/kg" />} />
              <Legend
                formatter={(value: string) =>
                  value === "arh2" ? "ARH² Network" : "Industry Average"
                }
                wrapperStyle={{ fontSize: "12px", color: axisColor, paddingTop: "12px" }}
              />
              <ReferenceLine
                y={45}
                stroke="#10b981"
                strokeDasharray="6 4"
                strokeOpacity={0.5}
                label={{ value: "Best Practice: 45 kWh/kg", position: "insideTopRight", fill: "#10b981", fontSize: 11 }}
              />
              <Line
                type="monotone"
                dataKey="arh2"
                name="arh2"
                stroke="#10b981"
                strokeWidth={2.5}
                dot={false}
                activeDot={{ r: 5, fill: "#10b981", strokeWidth: 0 }}
              />
              <Line
                type="monotone"
                dataKey="industry"
                name="industry"
                stroke="#94a3b8"
                strokeWidth={2}
                strokeDasharray="6 4"
                dot={false}
                activeDot={{ r: 4, fill: "#94a3b8", strokeWidth: 0 }}
              />
            </LineChart>
          </ResponsiveContainer>
        </div>

        {/* ── Section 6: Green Score card ───────────────────────────────────── */}
        <div className="rounded-3xl bg-gradient-to-br from-emerald-950 to-slate-900 p-12">
          <div className="mx-auto max-w-3xl text-center">
            <p className="mb-2 font-mono text-xs font-semibold uppercase tracking-widest text-emerald-400">
              Sustainability rating
            </p>
            <h2 className="mb-10 text-2xl font-bold text-white">ARH² Green Score</h2>

            <GreenScoreRing score={94} />

            <p className="mt-2 text-sm text-slate-400">out of 100 — Excellent</p>

            {/* Sub-scores */}
            <div className="mt-10 grid grid-cols-1 gap-6 sm:grid-cols-3">
              {[
                { label: "Renewable Energy Use", value: "94.7%" },
                { label: "Production Efficiency", value: "91%" },
                { label: "Uptime & Reliability",  value: "99.7%" },
              ].map((s) => (
                <div
                  key={s.label}
                  className="rounded-2xl border border-white/10 bg-white/5 px-6 py-5 text-center backdrop-blur-sm"
                >
                  <p className="text-3xl font-bold text-emerald-400">{s.value}</p>
                  <p className="mt-1.5 text-sm text-slate-400">{s.label}</p>
                </div>
              ))}
            </div>
          </div>
        </div>

      </div>
    </div>
  )
}
