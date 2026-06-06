import Link from "next/link"

const links = {
  Product: [
    { label: "Dashboard",      href: "/dashboard" },
    { label: "Network Map",    href: "/#map" },
    { label: "Analytics",      href: "/dashboard/analytics" },
    { label: "Safety Monitor", href: "/dashboard/safety" },
  ],
  Company: [
    { label: "About",    href: "/about" },
    { label: "Careers",  href: "/careers" },
    { label: "Blog",     href: "/blog" },
    { label: "Contact",  href: "/contact" },
  ],
  Legal: [
    { label: "Privacy Policy",   href: "/privacy" },
    { label: "Terms of Service", href: "/terms" },
    { label: "Cookie Policy",    href: "/cookies" },
  ],
}

export function Footer() {
  return (
    <footer className="border-t border-white/10 bg-slate-950">
      <div className="mx-auto max-w-7xl px-6 py-16">
        <div className="grid gap-12 lg:grid-cols-5">
          <div className="lg:col-span-2">
            <Link href="/" className="flex items-center gap-2.5">
              <div className="flex h-8 w-8 items-center justify-center rounded-lg bg-emerald-500">
                <span className="text-sm font-bold text-white">AR</span>
              </div>
              <span className="text-lg font-semibold text-white">
                ARH<sup className="text-xs leading-none">2</sup>
              </span>
            </Link>
            <p className="mt-4 max-w-xs text-sm leading-relaxed text-white/50">
              Building the infrastructure of the hydrogen economy. Real-time monitoring,
              cloud control, safety-first.
            </p>
          </div>

          {Object.entries(links).map(([category, items]) => (
            <div key={category}>
              <h3 className="mb-4 text-xs font-semibold uppercase tracking-wider text-white/40">
                {category}
              </h3>
              <ul className="space-y-3">
                {items.map((link) => (
                  <li key={link.href}>
                    <Link
                      href={link.href}
                      className="text-sm text-white/60 transition-colors hover:text-white"
                    >
                      {link.label}
                    </Link>
                  </li>
                ))}
              </ul>
            </div>
          ))}
        </div>

        <div className="mt-12 flex flex-col items-center justify-between gap-4 border-t border-white/10 pt-8 sm:flex-row">
          <p className="text-xs text-white/30">
            © {new Date().getFullYear()} ARH₂. All rights reserved.
          </p>
          <p className="text-xs text-white/30">Powering the hydrogen future</p>
        </div>
      </div>
    </footer>
  )
}
