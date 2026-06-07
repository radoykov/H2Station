import type { Metadata } from "next"
import { StationsView } from "./stations-view"

export const metadata: Metadata = {
  title: "Station Finder",
}

export default function StationsPage() {
  return <StationsView />
}
