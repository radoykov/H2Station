import type { Metadata } from "next"
import { Providers } from "./providers"
import "@workspace/ui/styles/globals.css"

export const metadata: Metadata = {
  title: {
    default: "ARH² — Hydrogen Refueling Network",
    template: "%s | ARH²",
  },
  description:
    "Intelligent hydrogen refueling station management across Europe and beyond. Real-time monitoring, cloud-connected, safety-first.",
}

export default function RootLayout({ children }: { children: React.ReactNode }) {
  return (
    <html lang="en" suppressHydrationWarning>
      <body>
        <Providers>{children}</Providers>
      </body>
    </html>
  )
}
