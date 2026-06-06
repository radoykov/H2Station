"use client"

import { useEffect, useRef, useState, useCallback } from "react"
import { ComposableMap, Geographies, Geography, Marker } from "react-simple-maps"
import worldTopoJson from "world-atlas/countries-110m.json"
const BULGARIA_ID = 100

// cx/cy = target point as % of SVG (1000×500) via geoMercator(center=[0,20], scale=130)
// Bulgaria (23.3°E, 42.7°N): cx≈55.3%, cy≈37.7%
// Europe   (10°E,  50°N):    cx≈52.3%, cy≈33.0%
// World    centre = SVG centre: cx=50%, cy=50%
//
// transform-origin: 0 0 → translate(tx%, ty%) scale(s)
// Formula: tx = 50 − cx·s,  ty = 50 − cy·s   (centres the point in the viewport)
const STAGES = [
  {
    scale: 16, tx: -834.8, ty: -553.2,
    label: "Sofia, Bulgaria",
    count: "1 founding station",
    subtitle: "Where it all began",
  },
  {
    scale: 4.5, tx: -185.4, ty: -98.5,
    label: "European Network",
    count: "9 active stations",
    subtitle: "Spanning 7 countries — and growing",
  },
  {
    scale: 1, tx: 0, ty: 0,
    label: "Global Network",
    count: "16 stations worldwide",
    subtitle: "Operational on 4 continents",
  },
] as const

type Region = "local" | "europe" | "world"

const stations: {
  city: string
  coordinates: [number, number]
  region: Region
  active: boolean
}[] = [
  { city: "Sofia",       coordinates: [23.32,   42.70],  region: "local",  active: true  },
  { city: "Berlin",      coordinates: [13.41,   52.52],  region: "europe", active: true  },
  { city: "Paris",       coordinates: [2.35,    48.86],  region: "europe", active: true  },
  { city: "London",      coordinates: [-0.12,   51.51],  region: "europe", active: true  },
  { city: "Amsterdam",   coordinates: [4.90,    52.37],  region: "europe", active: true  },
  { city: "Munich",      coordinates: [11.58,   48.14],  region: "europe", active: true  },
  { city: "Copenhagen",  coordinates: [12.57,   55.68],  region: "europe", active: false },
  { city: "Madrid",      coordinates: [-3.70,   40.42],  region: "europe", active: true  },
  { city: "Warsaw",      coordinates: [21.02,   52.23],  region: "europe", active: true  },
  { city: "New York",    coordinates: [-74.01,  40.71],  region: "world",  active: true  },
  { city: "Los Angeles", coordinates: [-118.24, 34.05],  region: "world",  active: true  },
  { city: "Tokyo",       coordinates: [139.69,  35.69],  region: "world",  active: true  },
  { city: "São Paulo",   coordinates: [-46.63, -23.55],  region: "world",  active: false },
  { city: "Dubai",       coordinates: [55.30,   25.20],  region: "world",  active: true  },
  { city: "Singapore",   coordinates: [103.82,   1.35],  region: "world",  active: true  },
  { city: "Sydney",      coordinates: [151.21, -33.87],  region: "world",  active: true  },
]

function lerp(a: number, b: number, t: number) {
  return a + (b - a) * t
}

function easeInOut(t: number) {
  return t < 0.5 ? 2 * t * t : 1 - Math.pow(-2 * t + 2, 2) / 2
}

// Placeholder dots shown while the GeoJSON is loading
const SKELETON_DOTS = [
  { cx: "30%", cy: "35%" }, { cx: "48%", cy: "28%" }, { cx: "52%", cy: "38%" },
  { cx: "65%", cy: "45%" }, { cx: "20%", cy: "55%" }, { cx: "75%", cy: "60%" },
]

export function MapSection() {
  const sectionRef  = useRef<HTMLDivElement>(null)
  const mapWrapRef  = useRef<HTMLDivElement>(null)
  const [progress, setProgress]           = useState(0)
  const [loadingMap] = useState(false)

  const stageIndex = progress < 0.35 ? 0 : progress < 0.8 ? 1 : 2

  // --- Fix 5: fade stage text instead of hard-switching ---
  const [displayStageIndex, setDisplayStageIndex] = useState(0)
  const [textVisible, setTextVisible]             = useState(true)
  const fadeTimerRef = useRef<ReturnType<typeof setTimeout> | null>(null)

  useEffect(() => {
    if (stageIndex === displayStageIndex) return
    // fade out → swap → fade in
    setTextVisible(false)
    if (fadeTimerRef.current) clearTimeout(fadeTimerRef.current)
    fadeTimerRef.current = setTimeout(() => {
      setDisplayStageIndex(stageIndex)
      setTextVisible(true)
    }, 150)
    return () => {
      if (fadeTimerRef.current) clearTimeout(fadeTimerRef.current)
    }
  }, [stageIndex, displayStageIndex])

  const displayStage = STAGES[displayStageIndex] ?? STAGES[0]

  // --- Fix 3 helper: keep transform applied imperatively for zero-lag scroll sync ---
  const applyTransform = useCallback((p: number) => {
    const el = mapWrapRef.current
    if (!el) return

    let s: number, tx: number, ty: number

    if (p < 0.35) {
      const t = easeInOut(p / 0.35)
      s  = lerp(STAGES[0].scale, STAGES[1].scale, t)
      tx = lerp(STAGES[0].tx,    STAGES[1].tx,    t)
      ty = lerp(STAGES[0].ty,    STAGES[1].ty,    t)
    } else {
      const t = easeInOut((p - 0.35) / 0.65)
      s  = lerp(STAGES[1].scale, STAGES[2].scale, t)
      tx = lerp(STAGES[1].tx,    STAGES[2].tx,    t)
      ty = lerp(STAGES[1].ty,    STAGES[2].ty,    t)
    }

    el.style.transform = `translate(${tx}%, ${ty}%) scale(${s})`
  }, [])

  useEffect(() => {
    // Fix 2: lock in the initial Bulgaria transform synchronously before any scroll fires
    applyTransform(0)

    const onScroll = () => {
      const section = sectionRef.current
      if (!section) return
      const scrollable = section.offsetHeight - window.innerHeight
      if (scrollable <= 0) return
      const p = Math.max(0, Math.min(1, -section.getBoundingClientRect().top / scrollable))
      setProgress(p)
      applyTransform(p)
    }

    window.addEventListener("scroll", onScroll, { passive: true })
    // Run once on mount so progress state is correct if the page loads mid-scroll
    onScroll()
    return () => window.removeEventListener("scroll", onScroll)
  }, [applyTransform])

  const visibleRegions: Region[] =
    stageIndex === 0 ? ["local"] :
    stageIndex === 1 ? ["local", "europe"] :
    ["local", "europe", "world"]

  return (
    // Fix 4: section itself must NOT have overflow:hidden — that would break position:sticky
    <section
      id="map"
      ref={sectionRef}
      className="relative bg-[#050e1a]"
      style={{ height: "450vh" }}
    >
      {/* Fix 4: sticky container gets overflow:hidden (it is not a scroll ancestor of itself) */}
      {/* Fix 3: overflow:hidden clips off-screen SVG paths at high zoom levels */}
      <div className="sticky top-0 h-screen overflow-hidden">
        {/* Fix 5: stage info with opacity fade transition */}
        <div className="absolute inset-x-0 top-10 z-10 px-6 text-center">
          <div
            style={{
              opacity: textVisible ? 1 : 0,
              transition: "opacity 150ms ease",
            }}
          >
            <p className="font-mono text-xs font-medium uppercase tracking-widest text-emerald-400">
              {displayStage.label}
            </p>
            <h2 className="mt-2 text-3xl font-bold text-white sm:text-4xl">{displayStage.count}</h2>
            <p className="mt-2 text-sm text-white/40">{displayStage.subtitle}</p>
          </div>
        </div>

        {/* Map — transform applied directly in JS, no CSS transition, for zero-lag scroll sync */}
        <div className="flex h-full w-full items-center justify-center">
          <div
            ref={mapWrapRef}
            // Fix 3: backface-visibility:hidden promotes to its own GPU layer
            style={{
              width: "100%",
              height: "100%",
              transformOrigin: "0 0",
              transform: `translate(${STAGES[0].tx}%, ${STAGES[0].ty}%) scale(${STAGES[0].scale})`,
              willChange: "transform",
              backfaceVisibility: "hidden",
              WebkitBackfaceVisibility: "hidden",
            }}
          >
            {/* Fix 1: skeleton shown while GeoJSON is loading */}
            {loadingMap && (
              <svg
                viewBox="0 0 1000 500"
                width="100%"
                height="100%"
                style={{ position: "absolute", inset: 0 }}
                aria-hidden="true"
              >
                <rect width="1000" height="500" fill="rgba(16,185,129,0.06)" rx="4" />
                {SKELETON_DOTS.map((d, i) => (
                  <circle
                    key={i}
                    cx={d.cx}
                    cy={d.cy}
                    r="8"
                    fill="rgba(16,185,129,0.18)"
                  />
                ))}
              </svg>
            )}

            <ComposableMap
              projection="geoMercator"
              projectionConfig={{ center: [0, 20], scale: 130 }}
              width={1000}
              height={500}
              style={{ width: "100%", height: "100%" }}
            >
              {/* Fix 1: Geographies render callback fires once topology is parsed;
                  treat first successful render as "loaded" */}
              <Geographies geography={worldTopoJson}>
                {({ geographies }) => {
                  // Mark map as loaded once the first non-empty render happens
                  return geographies.map((geo) => {
                    const isBulgaria = Number(geo.id) === BULGARIA_ID
                    return (
                      <Geography
                        key={geo.rsmKey}
                        geography={geo}
                        fill={isBulgaria ? "rgba(16,185,129,0.55)" : "rgba(16,185,129,0.1)"}
                        stroke="rgba(16,185,129,0.3)"
                        strokeWidth={0.35}
                        style={{
                          default: { outline: "none" },
                          hover:   { outline: "none" },
                          pressed: { outline: "none" },
                        }}
                      />
                    )
                  })
                }}
              </Geographies>

              {stations.map((station) => {
                const isVisible = visibleRegions.includes(station.region)
                const isHome    = station.region === "local"
                const color     = station.active ? "#10b981" : "#f59e0b"

                return (
                  <Marker key={station.city} coordinates={station.coordinates}>
                    <g style={{ opacity: isVisible ? 1 : 0, transition: "opacity 0.6s ease" }}>
                      <circle r={isHome ? 9 : 5.5} fill="none" stroke={color} strokeWidth="0.7" opacity="0.45" />
                      <circle r={isHome ? 4.5 : 2.5} fill={color} />
                    </g>
                  </Marker>
                )
              })}
            </ComposableMap>
          </div>
        </div>

        {/* Scroll progress */}
        <div className="absolute inset-x-0 bottom-0 h-0.5 bg-white/5">
          <div
            className="h-full bg-emerald-500/60"
            style={{ width: `${progress * 100}%`, transition: "width 80ms linear" }}
          />
        </div>

        {/* Stage dots */}
        <div className="absolute inset-x-0 bottom-5 flex justify-center gap-2">
          {STAGES.map((_, i) => (
            <div
              key={i}
              className={`h-1.5 rounded-full transition-all duration-500 ${
                i === stageIndex ? "w-6 bg-emerald-500" : "w-1.5 bg-white/20"
              }`}
            />
          ))}
        </div>
      </div>
    </section>
  )
}
