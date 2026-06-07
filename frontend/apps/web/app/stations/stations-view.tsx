"use client"

import React, { useState, useMemo, useRef, useCallback } from "react"
import { Navbar } from "@/components/layout/navbar"
import { StationsMap } from "@/components/map/stations-map"
import { stations, type Station } from "./data"

// ─── Status helpers ──────────────────────────────────────────────────────────

const STATUS_LABEL: Record<Station["status"], string> = {
  active:      "Active",
  maintenance: "Maintenance",
  offline:     "Offline",
}

const STATUS_DOT_CLASS: Record<Station["status"], string> = {
  active:      "bg-emerald-500",
  maintenance: "bg-amber-400",
  offline:     "bg-red-400",
}

const STATUS_BADGE_CLASS: Record<Station["status"], string> = {
  active:      "bg-emerald-500/15 text-emerald-400 ring-1 ring-emerald-500/30",
  maintenance: "bg-amber-400/15 text-amber-400 ring-1 ring-amber-400/30",
  offline:     "bg-red-400/15 text-red-400 ring-1 ring-red-400/30",
}

const STATUS_ID_CLASS: Record<Station["status"], string> = {
  active:      "text-emerald-500 dark:text-emerald-400",
  maintenance: "text-amber-500 dark:text-amber-400",
  offline:     "text-red-500 dark:text-red-400",
}

// ─── Unique countries ─────────────────────────────────────────────────────────

const ALL_COUNTRIES = Array.from(new Set(stations.map((s) => s.country))).sort()

// ─── Small shared components ─────────────────────────────────────────────────

function StatusBadge({ status, large }: { status: Station["status"]; large?: boolean }) {
  return (
    <span
      className={[
        "inline-flex items-center gap-1.5 rounded-full font-medium",
        large ? "px-3 py-1 text-sm" : "px-2.5 py-0.5 text-xs",
        STATUS_BADGE_CLASS[status],
      ].join(" ")}
    >
      <span className={["rounded-full", large ? "h-2 w-2" : "h-1.5 w-1.5", STATUS_DOT_CLASS[status]].join(" ")} />
      {STATUS_LABEL[status]}
    </span>
  )
}

function H2Bar({
  available,
  capacity,
  compact,
}: {
  available: number
  capacity: number
  compact?: boolean
}) {
  const pct = capacity > 0 ? Math.min(100, (available / capacity) * 100) : 0
  const color =
    pct > 50 ? "bg-emerald-500" : pct > 20 ? "bg-amber-400" : "bg-red-400"

  if (compact) {
    return (
      <div className="h-1 w-full overflow-hidden rounded-full bg-slate-200 dark:bg-white/10">
        <div
          className={["h-full rounded-full transition-all duration-700", color].join(" ")}
          style={{ width: `${pct}%` }}
        />
      </div>
    )
  }

  return (
    <div className="space-y-1.5">
      <div className="flex justify-between text-xs text-slate-500 dark:text-white/40">
        <span>H₂ Available</span>
        <span>
          {available} / {capacity} kg
        </span>
      </div>
      <div className="h-1.5 w-full overflow-hidden rounded-full bg-slate-200 dark:bg-white/10">
        <div
          className={["h-full rounded-full transition-all duration-700", color].join(" ")}
          style={{ width: `${pct}%` }}
        />
      </div>
    </div>
  )
}

// ─── Stat chip ────────────────────────────────────────────────────────────────

function StatChip({ label, value }: { label: string; value: React.ReactNode }) {
  return (
    <div className="rounded-xl border border-slate-200 bg-slate-50 p-3 dark:border-white/8 dark:bg-white/[0.03]">
      <p className="text-[10px] font-medium uppercase tracking-wider text-slate-400 dark:text-white/30">
        {label}
      </p>
      <p className="mt-1 text-sm font-semibold text-slate-900 dark:text-white">{value}</p>
    </div>
  )
}

// ─── Station list card ───────────────────────────────────────────────────────

function StationCard({
  station,
  selected,
  onClick,
}: {
  station: Station
  selected: boolean
  onClick: () => void
}) {
  const pct =
    station.dailyCapacity > 0
      ? Math.min(100, (station.h2Available / station.dailyCapacity) * 100)
      : 0

  return (
    <button
      onClick={onClick}
      className={[
        "w-full rounded-xl border p-3.5 text-left transition-all duration-150",
        selected
          ? "border-emerald-500/50 bg-emerald-500/5 shadow-sm dark:bg-emerald-500/[0.07]"
          : "border-slate-200 bg-white hover:border-slate-300 hover:bg-slate-50 dark:border-white/8 dark:bg-white/[0.02] dark:hover:border-white/15 dark:hover:bg-white/[0.04]",
      ].join(" ")}
    >
      {/* Top row: ID + status */}
      <div className="flex items-center justify-between gap-2">
        <span
          className={[
            "font-mono text-[11px] font-bold tracking-wide",
            STATUS_ID_CLASS[station.status],
          ].join(" ")}
        >
          {station.stationId}
        </span>
        <StatusBadge status={station.status} />
      </div>

      {/* Name + location */}
      <div className="mt-1.5">
        <p className="truncate text-sm font-semibold text-slate-900 dark:text-white">
          {station.name}
        </p>
        <p className="truncate text-xs text-slate-500 dark:text-white/40">
          {station.city}, {station.country}
        </p>
      </div>

      {/* H2 bar */}
      <div className="mt-2.5">
        <H2Bar available={station.h2Available} capacity={station.dailyCapacity} compact />
      </div>

      {/* Bottom row: dispensers + pressure + price */}
      <div className="mt-2 flex items-center gap-2 text-xs text-slate-500 dark:text-white/40">
        <span className="flex items-center gap-1">
          {/* nozzle icon */}
          <svg className="h-3 w-3 opacity-60" viewBox="0 0 20 20" fill="currentColor">
            <path d="M3 4a1 1 0 011-1h3a1 1 0 011 1v1h2V4a1 1 0 011-1h3a1 1 0 011 1v4a1 1 0 01-1 1h-1v6a1 1 0 01-1 1H7a1 1 0 01-1-1V9H5a1 1 0 01-1-1V4z" />
          </svg>
          {station.dispensers}
        </span>
        <span className="text-slate-300 dark:text-white/15">·</span>
        <span className="rounded bg-slate-100 px-1.5 py-0.5 font-mono text-[10px] dark:bg-white/8">
          {station.pressure}
        </span>
        <span className="ml-auto font-semibold text-slate-700 dark:text-white/60">
          €{station.pricePerKg.toFixed(2)}<span className="font-normal">/kg</span>
        </span>
      </div>
    </button>
  )
}

// ─── Detail panel ─────────────────────────────────────────────────────────────

function DetailPanel({
  station,
  onClose,
}: {
  station: Station
  onClose: () => void
}) {
  const directionsUrl = `https://www.google.com/maps/search/?api=1&query=${station.coordinates[0]},${station.coordinates[1]}`
  const pct =
    station.dailyCapacity > 0
      ? Math.min(100, (station.h2Available / station.dailyCapacity) * 100)
      : 0
  const barColor =
    pct > 50 ? "bg-emerald-500" : pct > 20 ? "bg-amber-400" : "bg-red-400"

  return (
    <div className="flex h-full flex-col overflow-y-auto">
      {/* ── Sticky header ─────────────────────────────────────────────── */}
      <div className="sticky top-0 z-10 border-b border-slate-200 bg-white/95 px-4 py-3 backdrop-blur dark:border-white/10 dark:bg-slate-950/95">
        <div className="flex items-center gap-2">
          <button
            onClick={onClose}
            className="flex h-7 w-7 flex-shrink-0 items-center justify-center rounded-lg text-slate-400 transition-colors hover:bg-slate-100 hover:text-slate-700 dark:hover:bg-white/8 dark:hover:text-white"
            aria-label="Back to list"
          >
            <svg className="h-4 w-4" fill="none" viewBox="0 0 24 24" stroke="currentColor">
              <path strokeLinecap="round" strokeLinejoin="round" strokeWidth={2} d="M15 19l-7-7 7-7" />
            </svg>
          </button>
          <div className="min-w-0 flex-1">
            <p className="truncate text-sm font-semibold text-slate-900 dark:text-white">
              {station.name}
            </p>
            <p className="truncate text-xs text-slate-500 dark:text-white/40">
              {station.city}, {station.country}
            </p>
          </div>
        </div>
      </div>

      <div className="space-y-4 p-4">
        {/* ── Status row ──────────────────────────────────────────────── */}
        <div className="flex flex-wrap items-center gap-2">
          <StatusBadge status={station.status} large />
          <span
            className={[
              "font-mono text-lg font-bold tracking-wide",
              STATUS_ID_CLASS[station.status],
            ].join(" ")}
          >
            {station.stationId}
          </span>
        </div>

        {/* ── H₂ availability card ─────────────────────────────────── */}
        <div className="rounded-xl border border-slate-200 bg-slate-50 p-4 dark:border-white/8 dark:bg-white/[0.03]">
          <div className="flex items-end justify-between gap-2">
            <div>
              <p className="text-[10px] font-medium uppercase tracking-wider text-slate-400 dark:text-white/30">
                H₂ Available
              </p>
              <p className="mt-0.5 text-2xl font-bold text-slate-900 dark:text-white">
                {station.h2Available}
                <span className="ml-1 text-sm font-normal text-slate-400 dark:text-white/40">kg</span>
              </p>
            </div>
            <span className="text-xs text-slate-400 dark:text-white/30">
              of {station.dailyCapacity} kg capacity
            </span>
          </div>
          <div className="mt-3 h-1.5 w-full overflow-hidden rounded-full bg-slate-200 dark:bg-white/10">
            <div
              className={["h-full rounded-full transition-all duration-700", barColor].join(" ")}
              style={{ width: `${pct}%` }}
            />
          </div>
        </div>

        {/* ── Stat chips grid ──────────────────────────────────────── */}
        <div className="grid grid-cols-2 gap-2">
          <StatChip
            label="Dispensers"
            value={<>{station.dispensers} <span className="text-xs font-normal text-slate-400 dark:text-white/30">nozzles</span></>}
          />
          <StatChip
            label="Pressure"
            value={station.pressure}
          />
          <StatChip
            label="Protocol"
            value={station.protocols[0]}
          />
          <StatChip
            label="Hours"
            value={station.openHours}
          />
          <StatChip
            label="Price"
            value={<>€{station.pricePerKg.toFixed(2)} <span className="text-xs font-normal text-slate-400 dark:text-white/30">/kg</span></>}
          />
          <StatChip
            label="Last Service"
            value={station.lastMaintenance}
          />
        </div>

        {/* ── Address block ────────────────────────────────────────── */}
        <div className="rounded-xl border border-slate-200 p-4 dark:border-white/8">
          <p className="mb-1.5 text-[10px] font-medium uppercase tracking-wider text-slate-400 dark:text-white/30">
            Address
          </p>
          <p className="text-sm text-slate-700 dark:text-white/70">{station.address}</p>
          <p className="mt-0.5 font-mono text-xs text-slate-400 dark:text-white/30">
            {station.coordinates[0].toFixed(4)}, {station.coordinates[1].toFixed(4)}
          </p>
          {/* Phone */}
          <a
            href={`tel:${station.phone}`}
            className="mt-2.5 flex items-center gap-1.5 text-sm font-medium text-emerald-600 transition-colors hover:text-emerald-500 dark:text-emerald-400 dark:hover:text-emerald-300"
          >
            <svg className="h-3.5 w-3.5 flex-shrink-0" fill="none" viewBox="0 0 24 24" stroke="currentColor">
              <path strokeLinecap="round" strokeLinejoin="round" strokeWidth={2} d="M3 5a2 2 0 012-2h3.28a1 1 0 01.948.684l1.498 4.493a1 1 0 01-.502 1.21l-2.257 1.13a11.042 11.042 0 005.516 5.516l1.13-2.257a1 1 0 011.21-.502l4.493 1.498a1 1 0 01.684.949V19a2 2 0 01-2 2h-1C9.716 21 3 14.284 3 6V5z" />
            </svg>
            {station.phone}
          </a>
        </div>

        {/* ── CTA buttons ──────────────────────────────────────────── */}
        <a
          href={directionsUrl}
          target="_blank"
          rel="noopener noreferrer"
          className="flex w-full items-center justify-center gap-2 rounded-xl bg-emerald-500 px-4 py-3 text-sm font-semibold text-white transition-colors hover:bg-emerald-400 active:bg-emerald-600"
        >
          <svg className="h-4 w-4" fill="none" viewBox="0 0 24 24" stroke="currentColor">
            <path
              strokeLinecap="round"
              strokeLinejoin="round"
              strokeWidth={2}
              d="M9 20l-5.447-2.724A1 1 0 013 16.382V5.618a1 1 0 011.447-.894L9 7m0 13l6-3m-6 3V7m6 10l4.553 2.276A1 1 0 0021 18.382V7.618a1 1 0 00-.553-.894L15 4m0 13V4m0 0L9 7"
            />
          </svg>
          Get Directions
        </a>

        <button
          onClick={onClose}
          className="flex w-full items-center justify-center gap-2 rounded-xl border border-slate-200 px-4 py-2.5 text-sm font-medium text-slate-600 transition-colors hover:bg-slate-50 dark:border-white/10 dark:text-white/60 dark:hover:bg-white/5"
        >
          <svg className="h-4 w-4" fill="none" viewBox="0 0 24 24" stroke="currentColor">
            <path strokeLinecap="round" strokeLinejoin="round" strokeWidth={2} d="M15 19l-7-7 7-7" />
          </svg>
          Back to List
        </button>
      </div>
    </div>
  )
}

// ─── Main view ────────────────────────────────────────────────────────────────

export function StationsView() {
  const [selectedId, setSelectedId]       = useState<string | null>(null)
  const [sidebarOpen, setSidebarOpen]     = useState(true)
  const [search, setSearch]               = useState("")
  const [statusFilter, setStatusFilter]   = useState<"all" | Station["status"]>("all")
  const [countryFilter, setCountryFilter] = useState<string>("all")
  const cardRefs = useRef<Record<string, HTMLDivElement | null>>({})

  const filtered = useMemo(() => {
    const q = search.toLowerCase()
    return stations.filter((s) => {
      const matchSearch =
        !q ||
        s.name.toLowerCase().includes(q) ||
        s.city.toLowerCase().includes(q) ||
        s.country.toLowerCase().includes(q) ||
        s.stationId.toLowerCase().includes(q)
      const matchStatus  = statusFilter === "all" || s.status === statusFilter
      const matchCountry = countryFilter === "all" || s.country === countryFilter
      return matchSearch && matchStatus && matchCountry
    })
  }, [search, statusFilter, countryFilter])

  const selectedStation = selectedId
    ? stations.find((s) => s.id === selectedId) ?? null
    : null

  const handleSelect = useCallback((station: Station) => {
    setSelectedId(station.id)
    setTimeout(() => {
      cardRefs.current[station.id]?.scrollIntoView({
        behavior: "smooth",
        block: "nearest",
      })
    }, 100)
  }, [])

  const handleClose = useCallback(() => setSelectedId(null), [])

  const statusTabs: { label: string; value: "all" | Station["status"] }[] = [
    { label: "All",         value: "all" },
    { label: "Active",      value: "active" },
    { label: "Maintenance", value: "maintenance" },
    { label: "Offline",     value: "offline" },
  ]

  const counts = useMemo(
    () => ({
      all:         stations.length,
      active:      stations.filter((s) => s.status === "active").length,
      maintenance: stations.filter((s) => s.status === "maintenance").length,
      offline:     stations.filter((s) => s.status === "offline").length,
    }),
    []
  )

  // ── Sidebar content (shared between desktop + mobile) ───────────────────────

  const searchAndFilters = (
    <div className="space-y-2.5">
      {/* Search */}
      <div className="relative">
        <svg
          className="pointer-events-none absolute left-3 top-1/2 h-4 w-4 -translate-y-1/2 text-slate-400 dark:text-white/30"
          fill="none"
          viewBox="0 0 24 24"
          stroke="currentColor"
        >
          <path strokeLinecap="round" strokeLinejoin="round" strokeWidth={2} d="M21 21l-6-6m2-5a7 7 0 11-14 0 7 7 0 0114 0z" />
        </svg>
        <input
          type="search"
          placeholder="Search by name, city, ID…"
          value={search}
          onChange={(e) => setSearch(e.target.value)}
          className="w-full rounded-xl border border-slate-200 bg-slate-50 py-2.5 pl-9 pr-3 text-sm text-slate-900 placeholder-slate-400 outline-none focus:border-emerald-500 focus:ring-1 focus:ring-emerald-500 dark:border-white/10 dark:bg-white/5 dark:text-white dark:placeholder-white/30"
        />
      </div>

      {/* Status tabs */}
      <div className="flex gap-1">
        {statusTabs.map((tab) => (
          <button
            key={tab.value}
            onClick={() => setStatusFilter(tab.value)}
            className={[
              "flex-1 rounded-lg px-1.5 py-1.5 text-xs font-medium transition-colors",
              statusFilter === tab.value
                ? "bg-emerald-500 text-white"
                : "text-slate-500 hover:bg-slate-100 dark:text-white/40 dark:hover:bg-white/8",
            ].join(" ")}
          >
            {tab.label}
            <span className="ml-0.5 opacity-60">
              {counts[tab.value as keyof typeof counts]}
            </span>
          </button>
        ))}
      </div>

      {/* Country filter */}
      <select
        value={countryFilter}
        onChange={(e) => setCountryFilter(e.target.value)}
        className="w-full rounded-xl border border-slate-200 bg-slate-50 px-3 py-2 text-sm text-slate-700 outline-none focus:border-emerald-500 focus:ring-1 focus:ring-emerald-500 dark:border-white/10 dark:bg-white/5 dark:text-white/70"
      >
        <option value="all">All countries ({stations.length})</option>
        {ALL_COUNTRIES.map((c) => (
          <option key={c} value={c}>
            {c} ({stations.filter((s) => s.country === c).length})
          </option>
        ))}
      </select>
    </div>
  )

  const stationList = (
    <div className="flex-1 overflow-y-auto p-3">
      <div className="space-y-2">
        {filtered.map((station) => (
          <div
            key={station.id}
            ref={(el) => { cardRefs.current[station.id] = el }}
          >
            <StationCard
              station={station}
              selected={selectedId === station.id}
              onClick={() => handleSelect(station)}
            />
          </div>
        ))}
        {filtered.length === 0 && (
          <div className="py-12 text-center">
            <svg className="mx-auto mb-3 h-8 w-8 text-slate-300 dark:text-white/15" fill="none" viewBox="0 0 24 24" stroke="currentColor">
              <path strokeLinecap="round" strokeLinejoin="round" strokeWidth={1.5} d="M9.172 16.172a4 4 0 015.656 0M9 10h.01M15 10h.01M21 12a9 9 0 11-18 0 9 9 0 0118 0z" />
            </svg>
            <p className="text-sm text-slate-400 dark:text-white/30">No stations match your filters.</p>
          </div>
        )}
      </div>
    </div>
  )

  return (
    <>
      <Navbar />

      {/* Full-height layout below fixed navbar */}
      <div className="flex h-screen flex-col pt-16">

        {/* ────────────────────────────────────────────────────────────── */}
        {/* Mobile layout (< lg)                                          */}
        {/* ────────────────────────────────────────────────────────────── */}
        <div className="flex flex-1 flex-col overflow-hidden lg:hidden">
          {/* Map — 55 vh */}
          <div className="relative" style={{ height: "55vh", flexShrink: 0 }}>
            <StationsMap
              stations={stations}
              selectedId={selectedId}
              onSelect={handleSelect}
            />

            {/* Bottom sheet — detail panel */}
            {selectedStation && (
              <div className="absolute inset-x-0 bottom-0 z-[1000] flex max-h-[75vh] flex-col overflow-y-auto rounded-t-2xl bg-white shadow-2xl dark:bg-slate-900">
                {/* Drag handle */}
                <div className="flex flex-shrink-0 items-center justify-between px-4 pt-3 pb-1">
                  <div className="mx-auto h-1 w-10 rounded-full bg-slate-300 dark:bg-white/20" />
                </div>
                <DetailPanel station={selectedStation} onClose={handleClose} />
              </div>
            )}
          </div>

          {/* Station list — 45 vh */}
          <div className="flex flex-1 flex-col overflow-hidden bg-white dark:bg-slate-950">
            <div className="border-b border-slate-200 px-3 pb-3 pt-3 dark:border-white/10">
              {searchAndFilters}
            </div>
            {stationList}
          </div>
        </div>

        {/* ────────────────────────────────────────────────────────────── */}
        {/* Desktop layout (lg+)                                          */}
        {/* ────────────────────────────────────────────────────────────── */}
        <div className="hidden flex-1 overflow-hidden lg:flex">
          {/* Left panel — 380 px, collapsible */}
          <div
            className="flex flex-shrink-0 flex-col overflow-hidden border-r border-slate-200 bg-white transition-[width] duration-300 ease-in-out dark:border-white/10 dark:bg-slate-950"
            style={{ width: sidebarOpen ? 380 : 0 }}
          >
            {/* Inner fixed-width wrapper keeps content from reflowing while collapsing */}
            <div className="flex h-full w-[380px] flex-col">
              {/* Header */}
              <div className="border-b border-slate-200 px-5 pb-4 pt-5 dark:border-white/10">
                <div className="flex items-center justify-between">
                  <div>
                    <h1 className="text-base font-bold text-slate-900 dark:text-white">
                      ARH² Station Finder
                    </h1>
                    <p className="mt-0.5 text-xs text-slate-500 dark:text-white/40">
                      {stations.length} stations worldwide
                    </p>
                  </div>
                  <div className="flex items-center gap-2">
                    {/* Live pulse indicator */}
                    <div className="flex items-center gap-1.5 text-xs text-emerald-500">
                      <span className="relative flex h-2 w-2">
                        <span className="absolute inline-flex h-full w-full animate-ping rounded-full bg-emerald-400 opacity-75" />
                        <span className="relative inline-flex h-2 w-2 rounded-full bg-emerald-500" />
                      </span>
                      Live
                    </div>
                    {/* Collapse sidebar */}
                    <button
                      type="button"
                      onClick={() => setSidebarOpen(false)}
                      aria-label="Hide panel"
                      className="flex h-7 w-7 items-center justify-center rounded-lg text-slate-400 transition-colors hover:bg-slate-100 hover:text-slate-700 dark:hover:bg-white/8 dark:hover:text-white"
                    >
                      <svg className="h-4 w-4" fill="none" viewBox="0 0 24 24" stroke="currentColor">
                        <path strokeLinecap="round" strokeLinejoin="round" strokeWidth={2} d="M15 19l-7-7 7-7" />
                      </svg>
                    </button>
                  </div>
                </div>
                <div className="mt-4">
                  {searchAndFilters}
                </div>
              </div>

              {/* Content: list → detail transition */}
              {selectedStation ? (
                <DetailPanel station={selectedStation} onClose={handleClose} />
              ) : (
                stationList
              )}
            </div>
          </div>

          {/* Map — fills remaining width */}
          <div className="relative flex-1 h-full">
            <StationsMap
              stations={stations}
              selectedId={selectedId}
              onSelect={handleSelect}
            />

            {/* Floating "show panel" button (only when collapsed) */}
            {!sidebarOpen && (
              <button
                type="button"
                onClick={() => setSidebarOpen(true)}
                aria-label="Show panel"
                className="absolute left-3 top-3 z-[500] flex h-9 w-9 items-center justify-center rounded-lg border border-emerald-500/30 bg-[#050e1a]/90 text-emerald-400 shadow-lg backdrop-blur transition-colors hover:border-emerald-500/60 hover:bg-emerald-500/15 hover:text-emerald-300"
              >
                <svg className="h-4 w-4" fill="none" viewBox="0 0 24 24" stroke="currentColor">
                  <path strokeLinecap="round" strokeLinejoin="round" strokeWidth={2} d="M4 6h16M4 12h16M4 18h16" />
                </svg>
              </button>
            )}
          </div>
        </div>

      </div>
    </>
  )
}
