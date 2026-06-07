import type { Metadata } from "next"
import { Navbar } from "@/components/layout/navbar"
import { Footer } from "@/components/layout/footer"
import { NetworkStatsView } from "@/components/network/network-stats-view"

export const metadata: Metadata = {
  title: "Green Network Stats",
}

export default function NetworkPage() {
  return (
    <>
      <Navbar />
      <main>
        <NetworkStatsView />
      </main>
      <Footer />
    </>
  )
}
