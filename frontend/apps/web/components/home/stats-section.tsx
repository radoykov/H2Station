"use client"

import { useEffect, useRef, useState } from "react"

type Stat = {
  target: number
  suffix: string
  label: string
  decimals?: number
}

const stats: Stat[] = [
  { target: 12,   suffix: "",    label: "Active stations" },
  { target: 2847, suffix: " kg", label: "H₂ dispensed today" },
  { target: 99.7, suffix: "%",   label: "Network uptime", decimals: 1 },
  { target: 7,    suffix: "",    label: "Countries connected" },
]

function AnimatedNumber({ target, suffix, decimals = 0 }: Pick<Stat, "target" | "suffix" | "decimals">) {
  const [value, setValue] = useState(0)
  const spanRef   = useRef<HTMLSpanElement>(null)
  const animated  = useRef(false)

  useEffect(() => {
    const observer = new IntersectionObserver(
      (entries) => {
        const entry = entries[0]
        if (!entry?.isIntersecting || animated.current) return
        animated.current = true

        const duration  = 1800
        const startTime = performance.now()

        const tick = (now: number) => {
          const raw   = (now - startTime) / duration
          const eased = 1 - Math.pow(1 - Math.min(raw, 1), 3)
          setValue(eased * target)
          if (raw < 1) requestAnimationFrame(tick)
        }

        requestAnimationFrame(tick)
      },
      { threshold: 0.5 },
    )

    if (spanRef.current) observer.observe(spanRef.current)
    return () => observer.disconnect()
  }, [target])

  return (
    <span ref={spanRef}>
      {value.toFixed(decimals)}
      {suffix}
    </span>
  )
}

export function StatsSection() {
  return (
    <section className="border-y border-slate-200 bg-slate-50 py-16 dark:border-white/10 dark:bg-slate-900/50">
      <div className="mx-auto max-w-7xl px-6">
        <div className="grid grid-cols-2 gap-8 lg:grid-cols-4">
          {stats.map((stat) => (
            <div key={stat.label} className="text-center">
              <div className="text-3xl font-bold text-slate-900 dark:text-white sm:text-4xl">
                <AnimatedNumber
                  target={stat.target}
                  suffix={stat.suffix}
                  decimals={stat.decimals}
                />
              </div>
              <div className="mt-1 text-sm text-slate-500 dark:text-white/50">{stat.label}</div>
            </div>
          ))}
        </div>
      </div>
    </section>
  )
}
