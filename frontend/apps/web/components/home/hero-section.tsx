import Link from "next/link"

export function HeroSection() {
  return (
    <section className="relative flex min-h-screen items-center justify-center overflow-hidden bg-white px-6 dark:bg-slate-950">
      {/* Gradient orbs */}
      <div className="pointer-events-none absolute inset-0">
        <div
          className="absolute left-1/4 top-1/4 h-96 w-96 -translate-x-1/2 -translate-y-1/2 rounded-full bg-emerald-400/15 blur-3xl dark:bg-emerald-500/10"
          style={{ animation: "floatOrb1 12s ease-in-out infinite" }}
        />
        <div
          className="absolute bottom-1/4 right-1/4 h-96 w-96 translate-x-1/2 translate-y-1/2 rounded-full bg-cyan-400/15 blur-3xl dark:bg-cyan-500/10"
          style={{ animation: "floatOrb2 16s ease-in-out infinite" }}
        />
        <div
          className="absolute left-1/2 top-1/2 h-64 w-64 -translate-x-1/2 -translate-y-1/2 rounded-full bg-emerald-300/10 blur-2xl dark:bg-emerald-400/5"
          style={{ animation: "floatOrb3 10s ease-in-out infinite" }}
        />
      </div>

      {/* Dot grid */}
      <div
        className="pointer-events-none absolute inset-0 opacity-[0.04] dark:opacity-[0.025]"
        style={{
          backgroundImage: "radial-gradient(circle, rgba(0,0,0,0.8) 1px, transparent 1px)",
          backgroundSize: "40px 40px",
        }}
      />

      <div className="relative z-10 mx-auto max-w-4xl text-center">
        <div className="mb-6 inline-flex items-center gap-2 rounded-full border border-emerald-500/25 bg-emerald-50 px-4 py-1.5 dark:bg-emerald-500/10">
          <span className="h-1.5 w-1.5 animate-pulse rounded-full bg-emerald-500" />
          <span className="text-xs font-medium text-emerald-700 dark:text-emerald-400">
            12 stations active across Europe
          </span>
        </div>

        <h1 className="mb-6 text-5xl font-bold leading-tight tracking-tight text-slate-900 dark:text-white sm:text-6xl lg:text-7xl">
          Hydrogen Refueling,
          <br />
          <span className="bg-gradient-to-r from-emerald-500 to-cyan-500 bg-clip-text text-transparent dark:from-emerald-400 dark:to-cyan-400">
            Reimagined
          </span>
        </h1>

        <p className="mx-auto mb-10 max-w-2xl text-lg leading-relaxed text-slate-600 dark:text-white/60">
          Connect, monitor, and manage your hydrogen refueling network with real-time sensor data,
          cloud-powered control, and automated safety protocols — all from one platform.
        </p>

        <div className="flex flex-col items-center gap-4 sm:flex-row sm:justify-center">
          <Link
            href="/register"
            className="inline-flex items-center gap-2 rounded-lg bg-emerald-500 px-6 py-3 text-sm font-semibold text-white transition-colors hover:bg-emerald-400"
          >
            Start your network
            <svg className="h-4 w-4" fill="none" viewBox="0 0 24 24" stroke="currentColor">
              <path strokeLinecap="round" strokeLinejoin="round" strokeWidth={2} d="M13 7l5 5m0 0l-5 5m5-5H6" />
            </svg>
          </Link>
          <Link
            href="/about"
            className="inline-flex items-center gap-2 rounded-lg border border-slate-300 px-6 py-3 text-sm font-medium text-slate-700 transition-colors hover:border-slate-400 hover:text-slate-900 dark:border-white/15 dark:text-white/70 dark:hover:border-white/30 dark:hover:text-white"
          >
            Learn more
          </Link>
        </div>

        <div className="mt-16 flex flex-wrap items-center justify-center gap-8 text-sm text-slate-400 dark:text-white/30">
          <span className="flex items-center gap-2">
            <span className="h-px w-8 bg-slate-300 dark:bg-white/20" />
            Enterprise-grade security
          </span>
          <span className="flex items-center gap-2">
            <span className="h-px w-8 bg-slate-300 dark:bg-white/20" />
            99.7% uptime SLA
          </span>
          <span className="flex items-center gap-2">
            <span className="h-px w-8 bg-slate-300 dark:bg-white/20" />
            ISO 27001 compliant
          </span>
        </div>
      </div>

      {/* Scroll indicator */}
      <div className="absolute bottom-10 left-1/2 -translate-x-1/2">
        <div className="flex flex-col items-center gap-2 text-slate-400 dark:text-white/20">
          <span className="text-xs uppercase tracking-widest">Scroll</span>
          <div className="flex h-8 w-5 items-start justify-center rounded-full border border-slate-300 py-1.5 dark:border-white/20">
            <div
              className="h-1.5 w-0.5 rounded-full bg-slate-400 dark:bg-white/40"
              style={{ animation: "scrollHint 1.5s ease-in-out infinite" }}
            />
          </div>
        </div>
      </div>

      <style>{`
        @keyframes floatOrb1 {
          0%, 100% { transform: translate(-50%, -50%) scale(1); }
          33%  { transform: translate(-45%, -55%) scale(1.05); }
          66%  { transform: translate(-55%, -45%) scale(0.95); }
        }
        @keyframes floatOrb2 {
          0%, 100% { transform: translate(50%, 50%) scale(1); }
          33%  { transform: translate(55%, 45%) scale(1.08); }
          66%  { transform: translate(45%, 55%) scale(0.92); }
        }
        @keyframes floatOrb3 {
          0%, 100% { transform: translate(-50%, -50%) scale(1); }
          50%  { transform: translate(-52%, -48%) scale(1.1); }
        }
        @keyframes scrollHint {
          0%, 100% { transform: translateY(0); opacity: 1; }
          50%       { transform: translateY(6px); opacity: 0.3; }
        }
      `}</style>
    </section>
  )
}
