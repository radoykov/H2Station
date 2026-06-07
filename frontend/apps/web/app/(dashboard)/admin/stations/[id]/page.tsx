import Link from "next/link"
import { stations } from "@/app/stations/data"
import StationDetailCharts from "@/components/dashboard/station-detail-charts"
import AdminStationSummary from "@/components/dashboard/admin-station-summary"

// ── Page ──────────────────────────────────────────────────────────────────────

type PageProps = { params: Promise<{ id: string }> }

export default async function StationDetailPage({ params }: PageProps) {
  const { id } = await params
  const station = stations.find((s) => s.id === id)

  if (!station) {
    return (
      <div className="flex flex-1 items-center justify-center p-12">
        <div className="text-center">
          <p className="text-4xl font-bold text-slate-300 dark:text-white/20">404</p>
          <p className="mt-2 text-slate-600 dark:text-white/60">
            Station <code className="font-mono text-slate-800 dark:text-white/80">{id}</code> not found
          </p>
          <Link
            href="/admin/stations"
            className="mt-4 inline-block rounded-lg border border-slate-200 bg-white px-4 py-2 text-sm text-slate-600 hover:bg-slate-100 hover:text-slate-900 transition-colors dark:border-white/10 dark:bg-white/5 dark:text-white/70 dark:hover:bg-white/10 dark:hover:text-white"
          >
            Back to stations
          </Link>
        </div>
      </div>
    )
  }

  return (
    <div className="pb-6">
      {/* Properties + diagram/charts (header, breadcrumb, KPIs, tabbed charts) */}
      <StationDetailCharts station={station} />

      {/* Consolidated station properties + maintenance history */}
      <AdminStationSummary station={station} />
    </div>
  )
}
