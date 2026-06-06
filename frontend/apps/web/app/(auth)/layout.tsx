import type { ReactNode } from "react"
import Link from "next/link"

function HydrogenGlobe() {
  // Sphere radius and centre (SVG viewport 480×480)
  const cx = 240
  const cy = 240
  const r = 160

  // --------------- longitude arcs (meridians) ---------------
  // Each meridian is an ellipse whose minor axis tilts at angle θ from vertical.
  // We approximate each with a cubic bezier projected onto the sphere.
  const meridianAngles = [0, 22.5, 45, 67.5, 90, 112.5, 135, 157.5] // 8 meridians

  // Build a meridian as two arcs (upper/lower hemisphere) using SVG arc commands.
  // For a tilted ellipse with tilt θ: the horizontal radius scales as r·|sin θ|.
  function meridianPath(angleDeg: number): string {
    const a = (angleDeg * Math.PI) / 180
    const rx = Math.abs(Math.sin(a)) * r + 1 // keep min 1 to avoid degenerate arc
    const ry = r
    // Large arc, sweep flags chosen so the arc goes around the sphere correctly
    return (
      `M ${cx} ${cy - ry} ` +
      `A ${rx} ${ry} 0 0 1 ${cx} ${cy + ry} ` +
      `A ${rx} ${ry} 0 0 1 ${cx} ${cy - ry} Z`
    )
  }

  // --------------- latitude arcs (parallels) ---------------
  // Latitudes at regular intervals — only show the half facing us (full ellipse).
  const latitudeOffsets = [-0.65, -0.35, 0, 0.35, 0.65] // as fraction of r

  function latitudePath(yFrac: number): string {
    const y = cy + yFrac * r
    const ell = Math.sqrt(1 - yFrac * yFrac) * r // horizontal semi-axis
    return (
      `M ${cx - ell} ${y} ` +
      `A ${ell} ${ell * 0.28} 0 0 0 ${cx + ell} ${y} ` +
      `A ${ell} ${ell * 0.28} 0 0 0 ${cx - ell} ${y} Z`
    )
  }

  // --------------- station dots ---------------
  // Positions hand-picked to sit on or near the sphere surface, avoiding dense overlap.
  const stations = [
    { x: cx - 110, y: cy - 80 },
    { x: cx - 50,  y: cy - 130 },
    { x: cx + 80,  y: cy - 100 },
    { x: cx + 140, y: cy - 20  },
    { x: cx + 120, y: cy + 80  },
    { x: cx + 40,  y: cy + 140 },
    { x: cx - 80,  y: cy + 120 },
    { x: cx - 150, y: cy + 30  },
    { x: cx - 60,  y: cy + 20  },
    { x: cx + 30,  y: cy - 40  },
    { x: cx - 10,  y: cy + 70  },
    { x: cx + 90,  y: cy + 30  },
  ]

  // --------------- connection lines between stations ---------------
  // Pairs chosen to create a sparse, elegant network feel.
  const connections: [number, number][] = [
    [0, 1], [1, 2], [2, 3], [3, 4], [4, 5],
    [5, 6], [6, 7], [7, 0], [1, 9], [9, 3],
    [8, 10], [10, 11], [11, 9], [6, 8], [8, 2],
  ]

  // Simple quadratic bezier control-point: pull toward the sphere centre slightly.
  function connectionPath(a: (typeof stations)[0], b: (typeof stations)[0]): string {
    const midX = (a.x + b.x) / 2
    const midY = (a.y + b.y) / 2
    // Nudge control point toward centre for a gentle curve
    const cpX = midX + (cx - midX) * 0.25
    const cpY = midY + (cy - midY) * 0.25
    return `M ${a.x} ${a.y} Q ${cpX} ${cpY} ${b.x} ${b.y}`
  }

  return (
    <>
      <style>{`
        @keyframes arh-pulse {
          0%, 100% { opacity: 0.7; transform: scale(1);   }
          50%       { opacity: 1;   transform: scale(1.35); }
        }
        @keyframes arh-float {
          0%, 100% { transform: translateY(0px);   }
          50%       { transform: translateY(-10px); }
        }
        @keyframes arh-glow-spin {
          from { transform: rotate(0deg);   }
          to   { transform: rotate(360deg); }
        }
        @keyframes arh-flicker {
          0%, 100% { opacity: 0.45; }
          40%       { opacity: 0.9;  }
          70%       { opacity: 0.55; }
        }
        .arh-globe-wrap {
          animation: arh-float 7s ease-in-out infinite;
        }
        .arh-station-dot {
          animation: arh-pulse 3s ease-in-out infinite;
          transform-origin: center;
        }
        .arh-conn-line {
          animation: arh-flicker 4s ease-in-out infinite;
        }
      `}</style>

      <div className="pointer-events-none flex flex-1 select-none items-center justify-center overflow-hidden">
        <div className="arh-globe-wrap relative">
          <svg
            viewBox="0 0 480 480"
            width="420"
            height="420"
            aria-hidden="true"
            xmlns="http://www.w3.org/2000/svg"
          >
            <defs>
              {/* Radial glow behind the sphere */}
              <radialGradient id="arh-bg-glow" cx="50%" cy="50%" r="50%">
                <stop offset="0%"   stopColor="#10b981" stopOpacity="0.18" />
                <stop offset="55%"  stopColor="#06b6d4" stopOpacity="0.07" />
                <stop offset="100%" stopColor="#0f172a" stopOpacity="0"    />
              </radialGradient>

              {/* Sphere surface gradient for depth */}
              <radialGradient id="arh-sphere-fill" cx="38%" cy="35%" r="60%">
                <stop offset="0%"   stopColor="#10b981" stopOpacity="0.08" />
                <stop offset="100%" stopColor="#0f172a" stopOpacity="0"    />
              </radialGradient>

              {/* Glow filter for dots and lines */}
              <filter id="arh-glow" x="-80%" y="-80%" width="260%" height="260%">
                <feGaussianBlur stdDeviation="3.5" result="blur" />
                <feMerge>
                  <feMergeNode in="blur" />
                  <feMergeNode in="SourceGraphic" />
                </feMerge>
              </filter>

              {/* Stronger glow for accent dots */}
              <filter id="arh-glow-strong" x="-120%" y="-120%" width="340%" height="340%">
                <feGaussianBlur stdDeviation="5" result="blur" />
                <feMerge>
                  <feMergeNode in="blur" />
                  <feMergeNode in="SourceGraphic" />
                </feMerge>
              </filter>

              {/* Clip to sphere boundary */}
              <clipPath id="arh-sphere-clip">
                <circle cx={cx} cy={cy} r={r + 2} />
              </clipPath>
            </defs>

            {/* ---- Background radial glow ---- */}
            <ellipse
              cx={cx} cy={cy}
              rx={r * 1.5} ry={r * 1.5}
              fill="url(#arh-bg-glow)"
            />

            {/* ---- Sphere surface tint ---- */}
            <circle
              cx={cx} cy={cy} r={r}
              fill="url(#arh-sphere-fill)"
            />

            {/* ---- Sphere outline ---- */}
            <circle
              cx={cx} cy={cy} r={r}
              fill="none"
              stroke="#10b981"
              strokeWidth="0.8"
              strokeOpacity="0.35"
              filter="url(#arh-glow)"
            />

            {/* ---- Meridians (longitude lines) ---- */}
            <g
              fill="none"
              stroke="#06b6d4"
              strokeWidth="0.7"
              strokeOpacity="0.22"
              clipPath="url(#arh-sphere-clip)"
            >
              {meridianAngles.map((angle) => (
                <path key={angle} d={meridianPath(angle)} />
              ))}
            </g>

            {/* ---- Parallels (latitude lines) ---- */}
            <g
              fill="none"
              stroke="#10b981"
              strokeWidth="0.7"
              strokeOpacity="0.18"
              clipPath="url(#arh-sphere-clip)"
            >
              {latitudeOffsets.map((yFrac) => (
                <path key={yFrac} d={latitudePath(yFrac)} />
              ))}
            </g>

            {/* ---- Connection lines between stations ---- */}
            {connections.map(([ai, bi], idx) => {
              const a = stations[ai]!
              const b = stations[bi]!
              // Stagger flicker animation per line
              const delay = `${(idx * 0.27) % 4}s`
              return (
                <path
                  key={idx}
                  className="arh-conn-line"
                  d={connectionPath(a, b)}
                  fill="none"
                  stroke={idx % 3 === 0 ? "#06b6d4" : "#10b981"}
                  strokeWidth="0.9"
                  strokeOpacity="0.55"
                  filter="url(#arh-glow)"
                  style={{ animationDelay: delay }}
                />
              )
            })}

            {/* ---- Station dots ---- */}
            {stations.map((s, idx) => {
              const isAccent = idx % 4 === 0
              const delay = `${(idx * 0.41) % 3}s`
              const color = idx % 2 === 0 ? "#10b981" : "#06b6d4"
              return (
                <g
                  key={idx}
                  className="arh-station-dot"
                  style={{ animationDelay: delay }}
                >
                  {/* Outer halo */}
                  <circle
                    cx={s.x} cy={s.y}
                    r={isAccent ? 7 : 5}
                    fill={color}
                    fillOpacity="0.12"
                    filter="url(#arh-glow-strong)"
                  />
                  {/* Core dot */}
                  <circle
                    cx={s.x} cy={s.y}
                    r={isAccent ? 3 : 2}
                    fill={color}
                    fillOpacity="0.95"
                    filter="url(#arh-glow)"
                  />
                </g>
              )
            })}

            {/* ---- Central H₂ atom motif ---- */}
            {/* Electron orbit ring 1 */}
            <ellipse
              cx={cx} cy={cy}
              rx="28" ry="10"
              fill="none"
              stroke="#10b981"
              strokeWidth="1"
              strokeOpacity="0.5"
              transform={`rotate(-35 ${cx} ${cy})`}
              filter="url(#arh-glow)"
            />
            {/* Electron orbit ring 2 */}
            <ellipse
              cx={cx} cy={cy}
              rx="28" ry="10"
              fill="none"
              stroke="#06b6d4"
              strokeWidth="1"
              strokeOpacity="0.4"
              transform={`rotate(35 ${cx} ${cy})`}
              filter="url(#arh-glow)"
            />
            {/* Nucleus */}
            <circle
              cx={cx} cy={cy} r="5"
              fill="#10b981"
              fillOpacity="0.9"
              filter="url(#arh-glow-strong)"
            />
            <circle
              cx={cx} cy={cy} r="2.5"
              fill="#ffffff"
              fillOpacity="0.95"
            />
          </svg>
        </div>
      </div>
    </>
  )
}

export default function AuthLayout({ children }: { children: ReactNode }) {
  return (
    <div className="grid min-h-screen lg:grid-cols-2">
      {/* Left panel — always dark, branded */}
      <div className="relative hidden flex-col bg-slate-950 lg:flex">
        {/* Top logo */}
        <div className="p-10">
          <Link href="/" className="flex items-center gap-2.5">
            <div className="flex h-8 w-8 items-center justify-center rounded-lg bg-emerald-500">
              <span className="text-sm font-bold text-white">AR</span>
            </div>
            <span className="text-lg font-semibold text-white">
              ARH<sup className="text-xs leading-none">2</sup>
            </span>
          </Link>
        </div>

        {/* Background accent */}
        <div className="pointer-events-none absolute inset-0 overflow-hidden">
          <div className="absolute left-1/2 top-1/3 h-80 w-80 -translate-x-1/2 -translate-y-1/2 rounded-full bg-emerald-500/6 blur-3xl" />
          <div className="absolute bottom-1/4 right-0 h-64 w-64 translate-x-1/2 rounded-full bg-cyan-500/5 blur-3xl" />
        </div>

        {/* Hydrogen globe illustration */}
        <div className="relative z-10 flex flex-1 flex-col justify-center">
          <HydrogenGlobe />
        </div>

        {/* Quote */}
        <div className="relative z-10 p-10">
          <blockquote className="text-sm leading-relaxed text-white/60">
            &ldquo;ARH² has transformed how we operate our refueling network. Real-time visibility,
            instant alerts, and the peace of mind that comes from knowing our safety systems are
            always on.&rdquo;
          </blockquote>
          <footer className="mt-3">
            <p className="text-sm font-medium text-white">Erik Lindström</p>
            <p className="text-xs text-white/35">Head of Operations, Nordic H2 Energy</p>
          </footer>
        </div>
      </div>

      {/* Right panel — form area, adapts to theme */}
      <div className="flex flex-col bg-white dark:bg-slate-950">
        {/* Mobile logo */}
        <div className="flex items-center p-6 lg:hidden">
          <Link href="/" className="flex items-center gap-2">
            <div className="flex h-7 w-7 items-center justify-center rounded-md bg-emerald-500">
              <span className="text-xs font-bold text-white">AR</span>
            </div>
            <span className="font-semibold text-slate-900 dark:text-white">
              ARH<sup className="text-xs leading-none">2</sup>
            </span>
          </Link>
        </div>
        <div className="flex flex-1 items-center justify-center px-6 py-12">
          {children}
        </div>
      </div>
    </div>
  )
}
