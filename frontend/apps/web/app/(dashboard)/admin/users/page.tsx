// ── Types ─────────────────────────────────────────────────────────────────────

type UserRole   = "ADMIN" | "OPERATOR" | "MAINTENANCE"
type UserStatus = "ACTIVE" | "INACTIVE"

type User = {
  id: string
  name: string
  email: string
  initials: string
  role: UserRole
  assignedStations: string
  lastLogin: string
  status: UserStatus
}

// ── Mock data ─────────────────────────────────────────────────────────────────

const users: User[] = [
  {
    id: "u1",
    name: "Alex Radoykov",
    email: "alex.radoykov@arh2.io",
    initials: "AR",
    role: "ADMIN",
    assignedStations: "All",
    lastLogin: "2026-06-06 09:30",
    status: "ACTIVE",
  },
  {
    id: "u2",
    name: "Maria Stefanova",
    email: "m.stefanova@arh2.io",
    initials: "MS",
    role: "ADMIN",
    assignedStations: "All",
    lastLogin: "2026-06-06 08:15",
    status: "ACTIVE",
  },
  {
    id: "u3",
    name: "Klaus Weber",
    email: "k.weber@arh2.io",
    initials: "KW",
    role: "OPERATOR",
    assignedStations: "berlin-n3, munich-south",
    lastLogin: "2026-06-05 17:42",
    status: "ACTIVE",
  },
  {
    id: "u4",
    name: "Sophie Dupont",
    email: "s.dupont@arh2.io",
    initials: "SD",
    role: "OPERATOR",
    assignedStations: "paris-ouest",
    lastLogin: "2026-06-06 07:00",
    status: "ACTIVE",
  },
  {
    id: "u5",
    name: "Alex Petrov",
    email: "a.petrov@arh2.io",
    initials: "AP",
    role: "MAINTENANCE",
    assignedStations: "sofia-hq, warsaw-expo",
    lastLogin: "2026-06-06 06:50",
    status: "ACTIVE",
  },
  {
    id: "u6",
    name: "James Carter",
    email: "j.carter@arh2.io",
    initials: "JC",
    role: "MAINTENANCE",
    assignedStations: "london-euston, amsterdam-port",
    lastLogin: "2026-06-04 14:20",
    status: "ACTIVE",
  },
  {
    id: "u7",
    name: "Yuki Tanaka",
    email: "y.tanaka@arh2.io",
    initials: "YT",
    role: "OPERATOR",
    assignedStations: "tokyo-haneda, singapore-tuas",
    lastLogin: "2026-06-03 10:05",
    status: "ACTIVE",
  },
  {
    id: "u8",
    name: "Pedro Alves",
    email: "p.alves@arh2.io",
    initials: "PA",
    role: "MAINTENANCE",
    assignedStations: "sao-paulo",
    lastLogin: "2026-05-28 08:30",
    status: "INACTIVE",
  },
]

const avatarColors = [
  "bg-emerald-600",
  "bg-blue-600",
  "bg-purple-600",
  "bg-amber-600",
  "bg-rose-600",
  "bg-indigo-600",
  "bg-teal-600",
  "bg-orange-600",
]

// ── Sub-components ────────────────────────────────────────────────────────────

function RoleBadge({ role }: { role: UserRole }) {
  const styles: Record<UserRole, string> = {
    ADMIN:       "bg-emerald-500/20 text-emerald-400 border-emerald-500/30",
    OPERATOR:    "bg-blue-500/20 text-blue-400 border-blue-500/30",
    MAINTENANCE: "bg-amber-500/20 text-amber-400 border-amber-500/30",
  }
  return (
    <span className={`inline-flex rounded border px-1.5 py-0.5 text-[9px] font-bold tracking-wider ${styles[role]}`}>
      {role}
    </span>
  )
}

function StatusIndicator({ status }: { status: UserStatus }) {
  return (
    <span className={`flex items-center gap-1.5 text-xs ${status === "ACTIVE" ? "text-emerald-400" : "text-white/30"}`}>
      <span className={`h-1.5 w-1.5 rounded-full ${status === "ACTIVE" ? "bg-emerald-400" : "bg-white/20"}`} />
      {status}
    </span>
  )
}

// ── Page ──────────────────────────────────────────────────────────────────────

export default function UsersPage() {
  return (
    <div className="p-6">
      {/* Header */}
      <div className="mb-6 flex items-center justify-between">
        <div>
          <h1 className="text-xl font-bold text-white">Users</h1>
          <p className="mt-1 text-sm text-white/50">Manage access and roles across the network</p>
        </div>
        <button className="rounded-lg bg-emerald-500 px-4 py-2 text-sm font-medium text-white hover:bg-emerald-400 transition-colors">
          + Invite User
        </button>
      </div>

      {/* Stats pills */}
      <div className="mb-6 flex gap-3">
        {[
          { label: "Total", count: users.length, color: "text-white" },
          { label: "Admin", count: users.filter((u) => u.role === "ADMIN").length, color: "text-emerald-400" },
          { label: "Operator", count: users.filter((u) => u.role === "OPERATOR").length, color: "text-blue-400" },
          { label: "Maintenance", count: users.filter((u) => u.role === "MAINTENANCE").length, color: "text-amber-400" },
        ].map((s) => (
          <div key={s.label} className="rounded-lg border border-white/10 bg-slate-900 px-4 py-2">
            <span className={`text-sm font-bold ${s.color}`}>{s.count}</span>
            <span className="ml-1.5 text-xs text-white/40">{s.label}</span>
          </div>
        ))}
      </div>

      {/* Table */}
      <div className="rounded-xl border border-white/10 bg-slate-900 overflow-hidden">
        <div className="overflow-x-auto">
          <table className="w-full text-sm">
            <thead>
              <tr className="border-b border-white/10">
                <th className="px-4 py-3 text-left text-[10px] font-semibold uppercase tracking-wider text-white/40">User</th>
                <th className="px-4 py-3 text-left text-[10px] font-semibold uppercase tracking-wider text-white/40">Role</th>
                <th className="px-4 py-3 text-left text-[10px] font-semibold uppercase tracking-wider text-white/40">Assigned Stations</th>
                <th className="px-4 py-3 text-left text-[10px] font-semibold uppercase tracking-wider text-white/40">Last Login</th>
                <th className="px-4 py-3 text-left text-[10px] font-semibold uppercase tracking-wider text-white/40">Status</th>
                <th className="px-4 py-3 text-left text-[10px] font-semibold uppercase tracking-wider text-white/40">Actions</th>
              </tr>
            </thead>
            <tbody className="divide-y divide-white/5">
              {users.map((user, idx) => (
                <tr key={user.id} className="hover:bg-white/5 transition-colors">
                  {/* Avatar + Name + Email */}
                  <td className="px-4 py-3">
                    <div className="flex items-center gap-3">
                      <div className={`flex h-8 w-8 flex-shrink-0 items-center justify-center rounded-full ${avatarColors[idx % avatarColors.length]} text-xs font-bold text-white`}>
                        {user.initials}
                      </div>
                      <div>
                        <p className="font-medium text-white">{user.name}</p>
                        <p className="text-xs text-white/40">{user.email}</p>
                      </div>
                    </div>
                  </td>
                  {/* Role */}
                  <td className="px-4 py-3">
                    <RoleBadge role={user.role} />
                  </td>
                  {/* Assigned stations */}
                  <td className="px-4 py-3">
                    <span className="font-mono text-xs text-white/50">{user.assignedStations}</span>
                  </td>
                  {/* Last login */}
                  <td className="px-4 py-3">
                    <span className="font-mono text-xs text-white/40">{user.lastLogin}</span>
                  </td>
                  {/* Status */}
                  <td className="px-4 py-3">
                    <StatusIndicator status={user.status} />
                  </td>
                  {/* Actions */}
                  <td className="px-4 py-3">
                    <div className="flex gap-1.5">
                      <button className="rounded border border-white/10 bg-white/5 px-2.5 py-1 text-[10px] font-medium text-white/60 hover:bg-white/10 hover:text-white transition-colors">
                        Edit
                      </button>
                      <button className="rounded border border-red-500/20 bg-red-500/5 px-2.5 py-1 text-[10px] font-medium text-red-400/70 hover:bg-red-500/10 hover:text-red-400 transition-colors">
                        Deactivate
                      </button>
                    </div>
                  </td>
                </tr>
              ))}
            </tbody>
          </table>
        </div>
      </div>
    </div>
  )
}
