"use client"

import { useState } from "react"
import { useRouter } from "next/navigation"
import { StationsMap } from "@/components/map/stations-map"
import { stations, type Station } from "@/app/stations/data"

// ── Client wrapper around the shared <StationsMap> ──────────────────────────────
// Holds selectedId state so the interactive map (pan/zoom + auto-zoom to the
// selected station) works inside the otherwise-server admin overview page.
// First click selects + auto-zooms; clicking the already-selected station opens
// its admin detail page.

export default function AdminStationsMap() {
  const router = useRouter()
  const [selectedId, setSelectedId] = useState<string | null>(null)

  const selectedStation = selectedId
    ? stations.find((s) => s.id === selectedId) ?? null
    : null

  function handleSelect(station: Station) {
    if (selectedId === station.id) {
      router.push(`/admin/stations/${station.id}`)
      return
    }
    setSelectedId(station.id)
  }

  return (
    <div className="rounded-xl border border-slate-200 bg-white p-3 shadow-sm dark:border-white/10 dark:bg-slate-900">
      <div className="mb-3 flex items-center justify-between px-1">
        <h2 className="text-sm font-semibold text-slate-700 dark:text-white/80">Network Map</h2>
        {selectedStation ? (
          <button
            onClick={() => router.push(`/admin/stations/${selectedStation.id}`)}
            className="rounded-md border border-emerald-500/30 bg-emerald-50 px-2.5 py-1 text-[11px] font-medium text-emerald-700 transition-colors hover:bg-emerald-100 dark:bg-emerald-500/10 dark:text-emerald-400 dark:hover:bg-emerald-500/20"
          >
            Open {selectedStation.name} →
          </button>
        ) : (
          <span className="text-[11px] text-slate-400 dark:text-white/30">Click a station to focus · click again to open</span>
        )}
      </div>
      <div className="h-[460px] w-full overflow-hidden rounded-lg">
        <StationsMap
          stations={stations}
          selectedId={selectedId}
          onSelect={handleSelect}
        />
      </div>
    </div>
  )
}
