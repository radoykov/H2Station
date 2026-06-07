import type { Metadata } from "next"
import Link from "next/link"
import { Navbar } from "@/components/layout/navbar"
import { Footer } from "@/components/layout/footer"

export const metadata: Metadata = {
  title: "About Us",
}

const milestones = [
  {
    year: "2022",
    event: "ARH² founded in Sofia, Bulgaria with a mission to digitize hydrogen refueling infrastructure.",
  },
  {
    year: "2023",
    event: "First station deployed in partnership with Nordic H2 Energy in Copenhagen — 99.9% uptime in year one.",
  },
  {
    year: "2024",
    event: "Reached 7 countries and 10 operational stations across Europe, dispensing over 1 million kg of H₂.",
  },
  {
    year: "2025",
    event: "Launched cloud platform v2 with real-time monitoring, predictive maintenance, and global network support.",
  },
]

const values = [
  { icon: "🛡️", title: "Safety First",  description: "We build every system with safety as the non-negotiable foundation." },
  { icon: "⚡", title: "Clean Energy",   description: "Every station we manage accelerates the transition to zero-emission transport." },
  { icon: "🔒", title: "Reliability",    description: "Our infrastructure runs 24/7. Downtime is not an option for essential fuel networks." },
  { icon: "🚀", title: "Innovation",     description: "We constantly push what's possible in hydrogen station management technology." },
]

const team = [
  { name: "Aleksander Radoykov", role: "CEO & Co-founder",    initials: "AR" },
  { name: "Erik Lindström",      role: "CTO & Co-founder",    initials: "EL" },
  { name: "Maria Kowalska",      role: "Head of Engineering", initials: "MK" },
  { name: "Thomas Weber",        role: "Head of Operations",  initials: "TW" },
]

export default function AboutPage() {
  return (
    <>
      <Navbar />
      <main className="bg-white dark:bg-slate-950">
        {/* Hero */}
        <section className="relative overflow-hidden px-6 pb-24 pt-40">
          <div className="pointer-events-none absolute inset-0">
            <div className="absolute left-1/2 top-0 h-96 w-96 -translate-x-1/2 rounded-full bg-emerald-400/10 blur-3xl dark:bg-emerald-500/8" />
          </div>
          <div className="relative mx-auto max-w-3xl text-center">
            <p className="mb-4 font-mono text-xs font-medium uppercase tracking-widest text-emerald-600 dark:text-emerald-400">
              Our story
            </p>
            <h1 className="text-5xl font-bold leading-tight text-slate-900 dark:text-white lg:text-6xl">
              Building the backbone of the hydrogen economy
            </h1>
            <p className="mt-6 text-lg leading-relaxed text-slate-600 dark:text-white/60">
              We started ARH² because we saw a critical gap: hydrogen refueling infrastructure
              was growing fast, but the software to operate it reliably, safely, and at scale simply
              didn&apos;t exist. So we built it.
            </p>
          </div>
        </section>

        {/* Mission */}
        <section className="border-y border-slate-200 px-6 py-20 dark:border-white/10">
          <div className="mx-auto max-w-7xl">
            <div className="grid gap-12 lg:grid-cols-2 lg:gap-20">
              <div>
                <p className="mb-3 font-mono text-xs font-medium uppercase tracking-widest text-emerald-600 dark:text-emerald-400">
                  Our mission
                </p>
                <h2 className="text-3xl font-bold text-slate-900 dark:text-white">
                  Accelerating the hydrogen transition through better infrastructure software
                </h2>
              </div>
              <div className="space-y-4 text-slate-600 dark:text-white/60">
                <p>
                  Hydrogen is one of the most promising pathways to decarbonizing heavy transport,
                  industry, and energy storage. But the transition depends on refueling infrastructure
                  that operators can trust completely.
                </p>
                <p>
                  ARH² provides the operational platform that makes hydrogen stations reliable,
                  safe, and economically viable — from a single station to a continent-wide network.
                </p>
              </div>
            </div>
          </div>
        </section>

        {/* Stats */}
        <section className="px-6 py-20">
          <div className="mx-auto max-w-7xl">
            <div className="grid grid-cols-2 gap-8 lg:grid-cols-4">
              {[
                { value: "12",     label: "Active stations" },
                { value: "7",      label: "Countries" },
                { value: "99.7%",  label: "Average uptime" },
                { value: "2M+ kg", label: "H₂ managed" },
              ].map((stat) => (
                <div key={stat.label} className="text-center">
                  <div className="text-4xl font-bold text-emerald-600 dark:text-emerald-400">{stat.value}</div>
                  <div className="mt-1 text-sm text-slate-500 dark:text-white/50">{stat.label}</div>
                </div>
              ))}
            </div>
          </div>
        </section>

        {/* Timeline */}
        <section className="border-t border-slate-200 px-6 py-20 dark:border-white/10">
          <div className="mx-auto max-w-3xl">
            <p className="mb-3 text-center font-mono text-xs font-medium uppercase tracking-widest text-emerald-600 dark:text-emerald-400">
              Timeline
            </p>
            <h2 className="mb-12 text-center text-3xl font-bold text-slate-900 dark:text-white">
              How we got here
            </h2>
            <div className="relative space-y-8 pl-8 before:absolute before:left-0 before:top-0 before:h-full before:w-px before:bg-slate-200 dark:before:bg-white/10">
              {milestones.map((m) => (
                <div key={m.year} className="relative">
                  <div className="absolute -left-[1.625rem] flex h-5 w-5 items-center justify-center rounded-full border border-emerald-500/40 bg-white dark:bg-slate-950">
                    <div className="h-1.5 w-1.5 rounded-full bg-emerald-500" />
                  </div>
                  <p className="mb-1 font-mono text-xs text-emerald-600 dark:text-emerald-400">{m.year}</p>
                  <p className="text-slate-600 dark:text-white/70">{m.event}</p>
                </div>
              ))}
            </div>
          </div>
        </section>

        {/* Values */}
        <section className="border-t border-slate-200 px-6 py-20 dark:border-white/10">
          <div className="mx-auto max-w-7xl">
            <p className="mb-3 text-center font-mono text-xs font-medium uppercase tracking-widest text-emerald-600 dark:text-emerald-400">
              What drives us
            </p>
            <h2 className="mb-12 text-center text-3xl font-bold text-slate-900 dark:text-white">
              Our values
            </h2>
            <div className="grid gap-6 sm:grid-cols-2 lg:grid-cols-4">
              {values.map((v) => (
                <div
                  key={v.title}
                  className="rounded-2xl border border-slate-200 bg-slate-50 p-6 dark:border-white/8 dark:bg-white/[0.03]"
                >
                  <div className="mb-3 text-3xl">{v.icon}</div>
                  <h3 className="mb-2 font-semibold text-slate-900 dark:text-white">{v.title}</h3>
                  <p className="text-sm leading-relaxed text-slate-500 dark:text-white/50">{v.description}</p>
                </div>
              ))}
            </div>
          </div>
        </section>

        {/* Team */}
        <section className="border-t border-slate-200 px-6 py-20 dark:border-white/10">
          <div className="mx-auto max-w-7xl">
            <p className="mb-3 text-center font-mono text-xs font-medium uppercase tracking-widest text-emerald-600 dark:text-emerald-400">
              The team
            </p>
            <h2 className="mb-12 text-center text-3xl font-bold text-slate-900 dark:text-white">
              People behind ARH<sup className="text-base">2</sup>
            </h2>
            <div className="mx-auto grid max-w-3xl gap-6 sm:grid-cols-2 lg:grid-cols-4">
              {team.map((member) => (
                <div key={member.name} className="text-center">
                  <div className="mx-auto mb-3 flex h-16 w-16 items-center justify-center rounded-full bg-emerald-100 text-lg font-bold text-emerald-700 dark:bg-emerald-500/10 dark:text-emerald-400">
                    {member.initials}
                  </div>
                  <div className="font-medium text-slate-900 dark:text-white">{member.name}</div>
                  <div className="text-sm text-slate-500 dark:text-white/40">{member.role}</div>
                </div>
              ))}
            </div>
          </div>
        </section>

        {/* CTA */}
        <section className="border-t border-slate-200 px-6 py-20 text-center dark:border-white/10">
          <h2 className="text-3xl font-bold text-slate-900 dark:text-white">Want to work with us?</h2>
          <p className="mt-3 text-slate-500 dark:text-white/50">
            We&apos;re always looking for people who care deeply about clean energy.
          </p>
          <div className="mt-8 flex flex-col items-center gap-4 sm:flex-row sm:justify-center">
            <Link
              href="/register"
              className="inline-flex items-center gap-2 rounded-lg bg-emerald-500 px-6 py-3 text-sm font-semibold text-white transition-colors hover:bg-emerald-400"
            >
              Get started
            </Link>
            <Link
              href="/contact"
              className="inline-flex items-center gap-2 rounded-lg border border-slate-300 px-6 py-3 text-sm font-medium text-slate-700 transition-colors hover:border-slate-400 hover:text-slate-900 dark:border-white/15 dark:text-white/70 dark:hover:border-white/30 dark:hover:text-white"
            >
              Contact us
            </Link>
          </div>
        </section>
      </main>
      <Footer />
    </>
  )
}
