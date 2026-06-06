import type { ReactNode } from "react"
import Link from "next/link"

const stationRows = [
  { name: "Sofia HQ",       region: "Bulgaria",   uptime: 99, active: true  },
  { name: "Berlin N3",      region: "Germany",    uptime: 97, active: true  },
  { name: "Copenhagen S1",  region: "Denmark",    uptime: 72, active: false },
]

function StationRow({
  name,
  region,
  uptime,
  active,
}: (typeof stationRows)[number]) {
  const barColor = active ? "bg-emerald-500" : "bg-amber-400"
  const dotColor = active ? "bg-emerald-400" : "bg-amber-400"
  const bars = 6
  const filledBars = Math.round((uptime / 100) * bars)

  return (
    <div className="flex items-center justify-between px-4 py-2.5">
      <div>
        <p className="text-sm text-white/80">{name}</p>
        <p className="text-xs text-white/35">{region}</p>
      </div>
      <div className="flex items-center gap-2.5">
        <div className="flex items-end gap-0.5">
          {Array.from({ length: bars }).map((_, i) => (
            <div
              key={i}
              className={`w-1 rounded-sm ${i < filledBars ? barColor : "bg-white/10"}`}
              style={{ height: `${8 + i * 2}px` }}
            />
          ))}
        </div>
        <div className={`h-1.5 w-1.5 rounded-full ${dotColor}`} />
        <span className="w-9 text-right font-mono text-xs text-white/60">{uptime}%</span>
      </div>
    </div>
  )
}

function DashboardPreview() {
  return (
    <div className="pointer-events-none mx-4 select-none">
      {/* Station status card */}
      <div className="overflow-hidden rounded-xl border border-white/10 bg-white/5 backdrop-blur-sm">
        <div className="flex items-center justify-between border-b border-white/10 px-4 py-2.5">
          <span className="text-xs font-medium uppercase tracking-wide text-white/50">
            Station Status
          </span>
          <span className="flex items-center gap-1.5 text-xs font-medium text-emerald-400">
            <span className="h-1.5 w-1.5 animate-pulse rounded-full bg-emerald-400" />
            LIVE
          </span>
        </div>
        <div className="divide-y divide-white/5">
          {stationRows.map((row) => (
            <StationRow key={row.name} {...row} />
          ))}
        </div>
      </div>

      {/* H₂ dispensed metric */}
      <div className="mt-3 rounded-xl border border-white/10 bg-white/5 p-4 backdrop-blur-sm">
        <p className="text-xs font-medium uppercase tracking-wide text-white/40">
          H₂ Dispensed Today
        </p>
        <p className="mt-1 text-2xl font-bold text-white">
          2,847{" "}
          <span className="text-sm font-normal text-white/40">kg</span>
        </p>
        <div className="mt-2.5 h-1.5 overflow-hidden rounded-full bg-white/10">
          <div className="h-full w-[74%] rounded-full bg-gradient-to-r from-emerald-500 to-cyan-400" />
        </div>
        <p className="mt-1.5 text-xs text-emerald-400">↑ 12.4% vs yesterday</p>
      </div>
    </div>
  )
}

export default function AuthLayout({ children }: { children: ReactNode }) {
  return (
    <div className="grid min-h-screen lg:grid-cols-2">
      {/* Left panel — always dark, branded */}
      <div className="relative hidden flex-col bg-slate-950 lg:flex">
        {/* Top logo */}
        <div className="p-10">
          <Link href="/" className="flex items-center gap-2.5">
            <div className="flex h-8 w-8 items-center justify-center rounded-lg bg-emerald-500">
              <span className="text-sm font-bold text-white">AR</span>
            </div>
            <span className="text-lg font-semibold text-white">
              ARH<sup className="text-xs leading-none">2</sup>
            </span>
          </Link>
        </div>

        {/* Background accent */}
        <div className="pointer-events-none absolute inset-0 overflow-hidden">
          <div className="absolute left-1/2 top-1/3 h-80 w-80 -translate-x-1/2 -translate-y-1/2 rounded-full bg-emerald-500/6 blur-3xl" />
          <div className="absolute bottom-1/4 right-0 h-64 w-64 translate-x-1/2 rounded-full bg-cyan-500/5 blur-3xl" />
        </div>

        {/* Dashboard mockup */}
        <div className="relative z-10 flex flex-1 flex-col justify-center gap-6 pb-4">
          <div className="px-4">
            <p className="mb-1 px-4 text-xs font-medium uppercase tracking-widest text-emerald-400">
              Live network overview
            </p>
            <p className="px-4 text-sm text-white/40">
              Real-time data from your hydrogen stations
            </p>
          </div>
          <DashboardPreview />
        </div>

        {/* Quote */}
        <div className="relative z-10 p-10">
          <blockquote className="text-sm leading-relaxed text-white/60">
            &ldquo;ARH² has transformed how we operate our refueling network. Real-time visibility,
            instant alerts, and the peace of mind that comes from knowing our safety systems are
            always on.&rdquo;
          </blockquote>
          <footer className="mt-3">
            <p className="text-sm font-medium text-white">Erik Lindström</p>
            <p className="text-xs text-white/35">Head of Operations, Nordic H2 Energy</p>
          </footer>
        </div>
      </div>

      {/* Right panel — form area, adapts to theme */}
      <div className="flex flex-col bg-white dark:bg-slate-950">
        {/* Mobile logo */}
        <div className="flex items-center p-6 lg:hidden">
          <Link href="/" className="flex items-center gap-2">
            <div className="flex h-7 w-7 items-center justify-center rounded-md bg-emerald-500">
              <span className="text-xs font-bold text-white">AR</span>
            </div>
            <span className="font-semibold text-slate-900 dark:text-white">
              ARH<sup className="text-xs leading-none">2</sup>
            </span>
          </Link>
        </div>
        <div className="flex flex-1 items-center justify-center px-6 py-12">
          {children}
        </div>
      </div>
    </div>
  )
}
