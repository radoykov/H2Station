/** @type {import('next').NextConfig} */
const nextConfig = {
  transpilePackages: ["@workspace/ui", "react-simple-maps", "leaflet", "react-leaflet", "recharts"],
}

export default nextConfig
