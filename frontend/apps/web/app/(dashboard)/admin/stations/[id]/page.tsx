import Link from "next/link"
import { stations } from "@/app/stations/data"
import StationDetailCharts from "@/components/dashboard/station-detail-charts"

// ── Page ──────────────────────────────────────────────────────────────────────

type PageProps = { params: Promise<{ id: string }> }

export default async function StationDetailPage({ params }: PageProps) {
  const { id } = await params
  const station = stations.find((s) => s.id === id)

  if (!station) {
    return (
      <div className="flex flex-1 items-center justify-center p-12">
        <div className="text-center">
          <p className="text-4xl font-bold text-white/20">404</p>
          <p className="mt-2 text-white/60">
            Station <code className="font-mono text-white/80">{id}</code> not found
          </p>
          <Link
            href="/dashboard/admin/stations"
            className="mt-4 inline-block rounded-lg border border-white/10 bg-white/5 px-4 py-2 text-sm text-white/70 hover:bg-white/10 hover:text-white transition-colors"
          >
            Back to stations
          </Link>
        </div>
      </div>
    )
  }

  return <StationDetailCharts station={station} />
}
