import Link from "next/link"
import { stations } from "@/app/stations/data"
import { ErrorLog } from "@/components/dashboard/error-log"

// ── Page ──────────────────────────────────────────────────────────────────────

type PageProps = { params: Promise<{ id: string }> }

export default async function MaintenanceStationDetailPage({ params }: PageProps) {
  const { id } = await params
  const station = stations.find((s) => s.id === id)

  if (!station) {
    return (
      <div className="flex flex-1 items-center justify-center p-12">
        <div className="text-center">
          <p className="text-4xl font-bold text-white/20">404</p>
          <p className="mt-2 text-white/60">Station not found</p>
          <Link
            href="/dashboard/maintenance"
            className="mt-4 inline-block rounded-lg border border-white/10 bg-white/5 px-4 py-2 text-sm text-white/70 hover:bg-white/10 hover:text-white transition-colors"
          >
            Back to overview
          </Link>
        </div>
      </div>
    )
  }

  return (
    <div className="space-y-6 p-6">
      {/* Breadcrumb */}
      <nav className="flex items-center gap-2 text-xs text-white/40">
        <Link href="/dashboard/maintenance" className="hover:text-white/70 transition-colors">
          Maintenance
        </Link>
        <span>/</span>
        <span className="font-mono text-white/70">{station.id.toUpperCase()}</span>
      </nav>

      {/* Header */}
      <div className="flex flex-wrap items-start justify-between gap-4">
        <div>
          <div className="flex items-center gap-3 flex-wrap">
            <h1 className="text-2xl font-bold text-white">{station.name}</h1>
            <span className="rounded bg-white/10 px-2 py-0.5 font-mono text-xs text-white/60">
              {station.stationId}
            </span>
            <span
              className={[
                "inline-flex rounded border px-2 py-0.5 text-[10px] font-semibold uppercase tracking-wide",
                station.status === "active"
                  ? "bg-emerald-500/20 text-emerald-400 border-emerald-500/30"
                  : station.status === "maintenance"
                    ? "bg-amber-500/20 text-amber-400 border-amber-500/30"
                    : "bg-red-500/20 text-red-400 border-red-500/30",
              ].join(" ")}
            >
              {station.status}
            </span>
          </div>
          <p className="mt-1 text-sm text-white/50">{station.address}</p>
        </div>
        <div className="flex gap-2">
          <button className="rounded-lg border border-white/10 bg-white/5 px-4 py-2 text-sm font-medium text-white/70 hover:bg-white/10 hover:text-white transition-colors">
            Report Issue
          </button>
          <Link
            href={`/dashboard/admin/stations/${station.id}`}
            className="rounded-lg border border-emerald-500/30 bg-emerald-500/10 px-4 py-2 text-sm font-medium text-emerald-400 hover:bg-emerald-500/20 transition-colors"
          >
            Admin View
          </Link>
        </div>
      </div>

      {/* Error Log — full fault/health picture */}
      <ErrorLog stationId={station.stationId} stationName={station.name} />
    </div>
  )
}
