"use client"

import "leaflet/dist/leaflet.css"
import { useEffect, useRef } from "react"
import { MapContainer, TileLayer, Marker, ZoomControl, useMap } from "react-leaflet"
import type { Map as LeafletMap } from "leaflet"
import type { Station } from "@/app/stations/data"

// ─── Custom div icons ────────────────────────────────────────────────────────

function makeIcon(station: Station, isSelected: boolean) {
  // eslint-disable-next-line @typescript-eslint/no-require-imports
  const L = require("leaflet")

  const colors: Record<Station["status"], { bg: string; ring: string; text: string }> = {
    active:      { bg: "#10b981", ring: "rgba(16,185,129,0.40)", text: "#fff" },
    maintenance: { bg: "#f59e0b", ring: "rgba(245,158,11,0.40)",  text: "#fff" },
    offline:     { bg: "#f87171", ring: "rgba(248,113,113,0.40)", text: "#fff" },
  }

  const { bg, ring, text } = colors[station.status]

  // Extract the numeric suffix from stationId, e.g. "ARH-BG-001" → "001"
  const num = station.stationId.split("-").pop() ?? "?"

  const size = isSelected ? 44 : 36
  const fontSize = isSelected ? 11 : 9
  const ringPx = isSelected ? 7 : 5
  const shadowBlur = isSelected ? 12 : 6

  // Dispenser badge (top-right corner)
  const badgeHtml = `
    <div style="
      position:absolute;top:-5px;right:-5px;
      min-width:16px;height:16px;
      border-radius:8px;
      background:#1e293b;
      border:1.5px solid ${bg};
      color:${bg};
      font-size:8px;font-weight:700;
      display:flex;align-items:center;justify-content:center;
      padding:0 3px;
      line-height:1;
    ">${station.dispensers}</div>`

  return L.divIcon({
    className: "",
    iconSize: [size, size],
    iconAnchor: [size / 2, size / 2],
    popupAnchor: [0, -(size / 2 + 4)],
    html: `
      <div style="position:relative;width:${size}px;height:${size}px;">
        <div style="
          width:${size}px;height:${size}px;
          border-radius:50%;
          background:${bg};
          box-shadow:0 0 0 ${ringPx}px ${ring}, 0 ${isSelected ? 4 : 2}px ${shadowBlur}px rgba(0,0,0,0.45);
          border:${isSelected ? 3 : 2}px solid rgba(255,255,255,${isSelected ? 0.95 : 0.8});
          display:flex;align-items:center;justify-content:center;
          cursor:pointer;
          transition:all 0.15s ease;
        ">
          <span style="
            color:${text};
            font-size:${fontSize}px;
            font-weight:800;
            font-family:ui-monospace,SFMono-Regular,Menlo,Monaco,Consolas,monospace;
            letter-spacing:-0.5px;
            line-height:1;
            user-select:none;
          ">${num}</span>
        </div>
        ${badgeHtml}
      </div>`,
  })
}

// ─── Fly-to helper ───────────────────────────────────────────────────────────

function FlyTo({ coords }: { coords: [number, number] | null }) {
  const map = useMap()
  const prev = useRef<string>("")

  useEffect(() => {
    if (!coords) return
    const key = coords.join(",")
    if (key === prev.current) return
    prev.current = key
    map.flyTo(coords, 13, { duration: 1.2, easeLinearity: 0.25 })
  }, [coords, map])

  return null
}

// ─── Main export ─────────────────────────────────────────────────────────────

interface StationsMapInnerProps {
  stations: Station[]
  selectedId: string | null
  onSelect: (station: Station) => void
}

export default function StationsMapInner({
  stations,
  selectedId,
  onSelect,
}: StationsMapInnerProps) {
  const mapRef = useRef<LeafletMap | null>(null)

  const selectedCoords =
    selectedId
      ? (stations.find((s) => s.id === selectedId)?.coordinates ?? null)
      : null

  return (
    <MapContainer
      center={[25, 10]}
      zoom={2.5}
      minZoom={2}
      maxZoom={18}
      scrollWheelZoom
      attributionControl={false}
      zoomControl={false}
      ref={mapRef}
      className="h-full w-full"
      style={{ background: "#0f172a" }}
    >
      <TileLayer
        url="https://{s}.tile.openstreetmap.org/{z}/{x}/{y}.png"
        className="map-tiles"
      />

      <ZoomControl position="topright" />
      <FlyTo coords={selectedCoords} />

      {stations.map((station) => (
        <Marker
          key={station.id}
          position={station.coordinates}
          icon={makeIcon(station, selectedId === station.id)}
          zIndexOffset={selectedId === station.id ? 1000 : 0}
          eventHandlers={{
            click: () => onSelect(station),
          }}
        />
      ))}
    </MapContainer>
  )
}
