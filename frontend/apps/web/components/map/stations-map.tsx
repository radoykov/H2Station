"use client"

import dynamic from "next/dynamic"
import type { Station } from "@/app/stations/data"

const StationsMapInner = dynamic(() => import("./stations-map-inner"), {
  ssr: false,
  loading: () => (
    <div className="flex h-full w-full items-center justify-center bg-slate-900">
      <div className="flex flex-col items-center gap-3">
        <div className="h-8 w-8 animate-spin rounded-full border-2 border-emerald-500 border-t-transparent" />
        <span className="text-sm text-slate-400">Loading map…</span>
      </div>
    </div>
  ),
})

interface StationsMapProps {
  stations: Station[]
  selectedId: string | null
  onSelect: (station: Station) => void
}

export function StationsMap({ stations, selectedId, onSelect }: StationsMapProps) {
  return (
    <div className="h-full w-full overflow-hidden">
      <StationsMapInner
        stations={stations}
        selectedId={selectedId}
        onSelect={onSelect}
      />
    </div>
  )
}
