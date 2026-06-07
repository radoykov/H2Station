declare module "react-simple-maps" {
  import type { CSSProperties, ReactNode, SVGProps } from "react"

  export interface ProjectionConfig {
    scale?: number
    center?: [number, number]
    rotate?: [number, number, number]
  }

  export interface ComposableMapProps {
    projection?: string
    projectionConfig?: ProjectionConfig
    width?: number
    height?: number
    style?: CSSProperties
    className?: string
    children?: ReactNode
  }

  export function ComposableMap(props: ComposableMapProps): JSX.Element

  export interface GeographiesProps {
    geography: string | object
    children: (args: { geographies: Geography[] }) => ReactNode
  }

  export interface Geography {
    rsmKey: string
    id: string | number
    properties: Record<string, unknown>
    type: string
    geometry: object
  }

  export interface GeographyProps extends Omit<SVGProps<SVGPathElement>, "style"> {
    geography: Geography
    style?: {
      default?: CSSProperties
      hover?: CSSProperties
      pressed?: CSSProperties
    }
    fill?: string
    stroke?: string
    strokeWidth?: number
    className?: string
  }

  export function Geographies(props: GeographiesProps): JSX.Element
  export function Geography(props: GeographyProps): JSX.Element

  export interface MarkerProps extends SVGProps<SVGGElement> {
    coordinates: [number, number]
    children?: ReactNode
  }

  export function Marker(props: MarkerProps): JSX.Element

  export interface LineProps extends SVGProps<SVGPathElement> {
    from: [number, number]
    to: [number, number]
  }

  export function Line(props: LineProps): JSX.Element

  export interface ZoomableGroupPosition {
    coordinates: [number, number]
    zoom: number
  }

  export interface ZoomableGroupProps {
    center?: [number, number]
    zoom?: number
    minZoom?: number
    maxZoom?: number
    translateExtent?: [[number, number], [number, number]]
    filterZoomEvent?: (event: unknown) => boolean
    onMoveStart?: (position: ZoomableGroupPosition, event: unknown) => void
    onMoveEnd?: (position: ZoomableGroupPosition, event: unknown) => void
    onMove?: (position: ZoomableGroupPosition, event: unknown) => void
    className?: string
    style?: CSSProperties
    children?: ReactNode
  }

  export function ZoomableGroup(props: ZoomableGroupProps): JSX.Element
}
