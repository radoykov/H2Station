import type { ReactNode } from "react"

type Feature = {
  icon: ReactNode
  title: string
  description: string
}

const features: Feature[] = [
  {
    icon: (
      <svg className="h-6 w-6" fill="none" viewBox="0 0 24 24" stroke="currentColor">
        <path strokeLinecap="round" strokeLinejoin="round" strokeWidth={1.5}
          d="M9 19v-6a2 2 0 00-2-2H5a2 2 0 00-2 2v6a2 2 0 002 2h2a2 2 0 002-2zm0 0V9a2 2 0 012-2h2a2 2 0 012 2v10m-6 0a2 2 0 002 2h2a2 2 0 002-2m0 0V5a2 2 0 012-2h2a2 2 0 012 2v14a2 2 0 01-2 2h-2a2 2 0 01-2-2z" />
      </svg>
    ),
    title: "Real-Time Monitoring",
    description:
      "Live telemetry from every sensor — pressure, flow rate, temperature, and hydrogen purity — unified in one intuitive dashboard.",
  },
  {
    icon: (
      <svg className="h-6 w-6" fill="none" viewBox="0 0 24 24" stroke="currentColor">
        <path strokeLinecap="round" strokeLinejoin="round" strokeWidth={1.5}
          d="M3 15a4 4 0 004 4h9a5 5 0 10-.1-9.999 5.002 5.002 0 10-9.78 2.096A4.001 4.001 0 003 15z" />
      </svg>
    ),
    title: "Cloud Network Control",
    description:
      "Centralize management across dozens of stations from anywhere in the world. One platform, complete control — no on-site visits required.",
  },
  {
    icon: (
      <svg className="h-6 w-6" fill="none" viewBox="0 0 24 24" stroke="currentColor">
        <path strokeLinecap="round" strokeLinejoin="round" strokeWidth={1.5}
          d="M9 12l2 2 4-4m5.618-4.016A11.955 11.955 0 0112 2.944a11.955 11.955 0 01-8.618 3.04A12.02 12.02 0 003 9c0 5.591 3.824 10.29 9 11.622 5.176-1.332 9-6.03 9-11.622 0-1.042-.133-2.052-.382-3.016z" />
      </svg>
    ),
    title: "Safety Automation",
    description:
      "Automated emergency shutdown protocols, continuous leak detection, and compliance reporting built into the core of every station.",
  },
  {
    icon: (
      <svg className="h-6 w-6" fill="none" viewBox="0 0 24 24" stroke="currentColor">
        <path strokeLinecap="round" strokeLinejoin="round" strokeWidth={1.5}
          d="M13 10V3L4 14h7v7l9-11h-7z" />
      </svg>
    ),
    title: "H₂ Analytics & Forecasting",
    description:
      "Track dispensed volumes, refueling sessions, equipment health, and revenue trends with customizable dashboards and automated reports.",
  },
]

export function FeaturesSection() {
  return (
    <section id="features" className="bg-white px-6 py-24 dark:bg-slate-950">
      <div className="mx-auto max-w-7xl">
        <div className="mx-auto mb-16 max-w-2xl text-center">
          <p className="mb-3 font-mono text-xs font-medium uppercase tracking-widest text-emerald-600 dark:text-emerald-400">
            Platform capabilities
          </p>
          <h2 className="text-4xl font-bold text-slate-900 dark:text-white">
            Everything you need to run
            <br />a hydrogen network
          </h2>
          <p className="mt-4 text-base leading-relaxed text-slate-500 dark:text-white/50">
            From a single station to a continent-wide network — ARH<sup className="text-xs">2</sup> scales with your ambitions.
          </p>
        </div>

        <div className="grid gap-6 sm:grid-cols-2 lg:grid-cols-4">
          {features.map((feature) => (
            <div
              key={feature.title}
              className="group rounded-2xl border border-slate-200 bg-slate-50 p-6 transition-colors hover:border-emerald-300 hover:bg-emerald-50/50 dark:border-white/8 dark:bg-white/[0.03] dark:hover:border-emerald-500/20 dark:hover:bg-white/[0.05]"
            >
              <div className="mb-4 inline-flex h-12 w-12 items-center justify-center rounded-xl bg-emerald-100 text-emerald-600 transition-colors group-hover:bg-emerald-200 dark:bg-emerald-500/10 dark:text-emerald-400 dark:group-hover:bg-emerald-500/20">
                {feature.icon}
              </div>
              <h3 className="mb-2 font-semibold text-slate-900 dark:text-white">{feature.title}</h3>
              <p className="text-sm leading-relaxed text-slate-500 dark:text-white/50">{feature.description}</p>
            </div>
          ))}
        </div>
      </div>
    </section>
  )
}
