"use client"

import { useCallback, useEffect, useRef, useState } from "react"
import { useTheme } from "next-themes"
import {
  ComposableMap,
  Geographies,
  Geography,
  Marker,
  ZoomableGroup,
} from "react-simple-maps"
import type { Station } from "@/app/stations/data"

const STATUS_COLOR: Record<Station["status"], string> = {
  active:      "#10b981",
  maintenance: "#f59e0b",
  offline:     "#f87171",
}

const MIN_ZOOM = 1
const MAX_ZOOM = 8
const DEFAULT_CENTER: [number, number] = [0, 20]
const DEFAULT_ZOOM = 1
const SELECTED_ZOOM = 4

type MapTheme = "dark" | "light"

// Per-theme palette for the map canvas, landmasses and controls.
const THEME = {
  dark: {
    bg:          "bg-[#050e1a]",
    geoFill:     "#0f2236",
    geoStroke:   "#1e3a5f",
    geoHover:    "#132d4a",
    markerStroke: "rgba(255,255,255,0.85)",
    labelFill:   "#fff",
    btn:         "border-emerald-500/30 bg-[#050e1a]/90 text-emerald-400 hover:border-emerald-500/60 hover:bg-emerald-500/15 hover:text-emerald-300",
  },
  light: {
    bg:          "bg-slate-100",
    geoFill:     "#dbe4ee",
    geoStroke:   "#94a3b8",
    geoHover:    "#cbd7e6",
    markerStroke: "rgba(15,23,42,0.65)",
    labelFill:   "#0f172a",
    btn:         "border-slate-300 bg-white/90 text-emerald-600 hover:border-emerald-500/60 hover:bg-emerald-50 hover:text-emerald-700",
  },
} as const

interface StationsMapInnerProps {
  stations: Station[]
  selectedId: string | null
  onSelect: (station: Station) => void
  theme?: MapTheme
}

interface MapPosition {
  center: [number, number]
  zoom: number
}

export default function StationsMapInner({
  stations,
  selectedId,
  onSelect,
  theme: themeProp,
}: StationsMapInnerProps) {
  // Follow the global app theme unless an explicit override is passed.
  const { resolvedTheme } = useTheme()
  const effectiveTheme: MapTheme =
    themeProp ?? (resolvedTheme === "light" ? "light" : "dark")
  const t = THEME[effectiveTheme]

  const [position, setPosition] = useState<MapPosition>({
    center: DEFAULT_CENTER,
    zoom: DEFAULT_ZOOM,
  })

  // Keep a ref to the latest position so an animation can start from wherever
  // the map currently is (without re-creating the animate callback each render).
  const positionRef = useRef(position)
  positionRef.current = position
  const rafRef = useRef<number | null>(null)

  const cancelAnim = useCallback(() => {
    if (rafRef.current !== null) {
      cancelAnimationFrame(rafRef.current)
      rafRef.current = null
    }
  }, [])

  // ── Smoothly animate (slow zoom + pan) to a target position ─────────────────
  const animateTo = useCallback(
    (target: MapPosition, duration = 1600) => {
      cancelAnim()
      const start = positionRef.current
      const startTime = performance.now()
      // ease-in-out cubic for a gentle, slow feel
      const ease = (t: number) =>
        t < 0.5 ? 4 * t * t * t : 1 - Math.pow(-2 * t + 2, 3) / 2

      const step = (now: number) => {
        const t = Math.min(1, (now - startTime) / duration)
        const e = ease(t)
        setPosition({
          center: [
            start.center[0] + (target.center[0] - start.center[0]) * e,
            start.center[1] + (target.center[1] - start.center[1]) * e,
          ],
          zoom: start.zoom + (target.zoom - start.zoom) * e,
        })
        if (t < 1) {
          rafRef.current = requestAnimationFrame(step)
        } else {
          rafRef.current = null
        }
      }
      rafRef.current = requestAnimationFrame(step)
    },
    [cancelAnim]
  )

  // ── Fly to the selected station when the selection changes ──────────────────
  useEffect(() => {
    if (!selectedId) return
    const station = stations.find((s) => s.id === selectedId)
    if (!station) return
    // Marker coords are [lng, lat] = [coordinates[1], coordinates[0]]
    animateTo({
      center: [station.coordinates[1], station.coordinates[0]],
      zoom: SELECTED_ZOOM,
    })
    // Only react to selection changes (not every station array identity change)
    // eslint-disable-next-line react-hooks/exhaustive-deps
  }, [selectedId])

  // Clean up any in-flight animation on unmount
  useEffect(() => cancelAnim, [cancelAnim])

  // ── Keep state in sync with manual pan/zoom so controls don't fight drag ────
  const handleMoveEnd = (pos: { coordinates: [number, number]; zoom: number }) => {
    cancelAnim()
    setPosition({ center: pos.coordinates, zoom: pos.zoom })
  }

  const clampZoom = (z: number) => Math.min(MAX_ZOOM, Math.max(MIN_ZOOM, z))

  const zoomIn = () =>
    animateTo({ ...positionRef.current, zoom: clampZoom(positionRef.current.zoom * 1.5) }, 500)
  const zoomOut = () =>
    animateTo({ ...positionRef.current, zoom: clampZoom(positionRef.current.zoom / 1.5) }, 500)
  const resetView = () =>
    animateTo({ center: DEFAULT_CENTER, zoom: DEFAULT_ZOOM }, 900)

  const btnClass =
    "flex h-9 w-9 items-center justify-center rounded-lg border shadow-lg backdrop-blur transition-colors " +
    t.btn

  return (
    <div className={`relative h-full w-full ${t.bg}`}>
      <ComposableMap
        projection="geoNaturalEarth1"
        projectionConfig={{ scale: 160 }}
        width={1000}
        height={500}
        style={{ width: "100%", height: "100%" }}
      >
        <ZoomableGroup
          center={position.center}
          zoom={position.zoom}
          minZoom={MIN_ZOOM}
          maxZoom={MAX_ZOOM}
          onMoveEnd={handleMoveEnd}
        >
          <Geographies geography="/world-110m.json">
            {({ geographies }) =>
              geographies.map((geo) => (
                <Geography
                  key={geo.rsmKey}
                  geography={geo}
                  fill={t.geoFill}
                  stroke={t.geoStroke}
                  strokeWidth={0.4}
                  style={{
                    default: { outline: "none" },
                    hover:   { fill: t.geoHover, outline: "none" },
                    pressed: { outline: "none" },
                  }}
                />
              ))
            }
          </Geographies>

          {stations.map((station) => {
            const isSelected = selectedId === station.id
            const fill = STATUS_COLOR[station.status]
            // Counter-scale marker radius so dots stay a sensible size when zoomed
            const baseR = isSelected ? 7 : 4.5
            const r = baseR / Math.sqrt(position.zoom)
            const num = station.stationId.split("-").pop() ?? "?"

            return (
              <Marker
                key={station.id}
                coordinates={[station.coordinates[1], station.coordinates[0]]}
                onClick={() => onSelect(station)}
              >
                {/* Outer glow ring */}
                <circle
                  r={r + 5 / Math.sqrt(position.zoom)}
                  fill={fill}
                  fillOpacity={isSelected ? 0.30 : 0.12}
                  style={{ pointerEvents: "none" }}
                />
                {/* Main dot */}
                <circle
                  r={r}
                  fill={fill}
                  stroke={t.markerStroke}
                  strokeWidth={(isSelected ? 2 : 1.5) / Math.sqrt(position.zoom)}
                  style={{ cursor: "pointer" }}
                />
                {/* Station number above dot when selected */}
                {isSelected && (
                  <text
                    textAnchor="middle"
                    y={-(r + 7 / Math.sqrt(position.zoom))}
                    style={{
                      fill: t.labelFill,
                      fontSize: 7 / Math.sqrt(position.zoom),
                      fontWeight: 700,
                      fontFamily: "ui-monospace, SFMono-Regular, monospace",
                      pointerEvents: "none",
                    }}
                  >
                    {num}
                  </text>
                )}
              </Marker>
            )
          })}
        </ZoomableGroup>
      </ComposableMap>

      {/* ── Zoom controls ────────────────────────────────────────────────── */}
      <div className="absolute bottom-4 right-4 z-[500] flex flex-col gap-1.5">
        <button type="button" onClick={zoomIn} aria-label="Zoom in" className={btnClass}>
          <svg className="h-4 w-4" fill="none" viewBox="0 0 24 24" stroke="currentColor">
            <path strokeLinecap="round" strokeLinejoin="round" strokeWidth={2} d="M12 4v16m8-8H4" />
          </svg>
        </button>
        <button type="button" onClick={zoomOut} aria-label="Zoom out" className={btnClass}>
          <svg className="h-4 w-4" fill="none" viewBox="0 0 24 24" stroke="currentColor">
            <path strokeLinecap="round" strokeLinejoin="round" strokeWidth={2} d="M20 12H4" />
          </svg>
        </button>
        <button type="button" onClick={resetView} aria-label="Reset view" className={btnClass}>
          <svg className="h-4 w-4" fill="none" viewBox="0 0 24 24" stroke="currentColor">
            <path strokeLinecap="round" strokeLinejoin="round" strokeWidth={2} d="M4 4v5h.582m15.356 2A8.001 8.001 0 004.582 9m0 0H9m11 11v-5h-.581m0 0a8.003 8.003 0 01-15.357-2m15.357 2H15" />
          </svg>
        </button>
      </div>
    </div>
  )
}
