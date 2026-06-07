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
  { id: "u1", name: "Alex Radoykov",   email: "alex.radoykov@arh2.io", initials: "AR", role: "ADMIN",       assignedStations: "All",                              lastLogin: "2026-06-06 09:30", status: "ACTIVE"   },
  { id: "u2", name: "Maria Stefanova", email: "m.stefanova@arh2.io",   initials: "MS", role: "ADMIN",       assignedStations: "All",                              lastLogin: "2026-06-06 08:15", status: "ACTIVE"   },
  { id: "u3", name: "Klaus Weber",     email: "k.weber@arh2.io",       initials: "KW", role: "OPERATOR",    assignedStations: "berlin-n3, munich-south",          lastLogin: "2026-06-05 17:42", status: "ACTIVE"   },
  { id: "u4", name: "Sophie Dupont",   email: "s.dupont@arh2.io",      initials: "SD", role: "OPERATOR",    assignedStations: "paris-ouest",                      lastLogin: "2026-06-06 07:00", status: "ACTIVE"   },
  { id: "u5", name: "Alex Petrov",     email: "a.petrov@arh2.io",      initials: "AP", role: "MAINTENANCE", assignedStations: "sofia-hq, warsaw-expo",            lastLogin: "2026-06-06 06:50", status: "ACTIVE"   },
  { id: "u6", name: "James Carter",    email: "j.carter@arh2.io",      initials: "JC", role: "MAINTENANCE", assignedStations: "london-euston, amsterdam-port",    lastLogin: "2026-06-04 14:20", status: "ACTIVE"   },
  { id: "u7", name: "Yuki Tanaka",     email: "y.tanaka@arh2.io",      initials: "YT", role: "OPERATOR",    assignedStations: "tokyo-haneda, singapore-tuas",     lastLogin: "2026-06-03 10:05", status: "ACTIVE"   },
  { id: "u8", name: "Pedro Alves",     email: "p.alves@arh2.io",       initials: "PA", role: "MAINTENANCE", assignedStations: "sao-paulo",                        lastLogin: "2026-05-28 08:30", status: "INACTIVE" },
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
    ADMIN:       "bg-emerald-50 text-emerald-700 border-emerald-200 dark:bg-emerald-500/20 dark:text-emerald-400 dark:border-emerald-500/30",
    OPERATOR:    "bg-blue-50 text-blue-700 border-blue-200 dark:bg-blue-500/20 dark:text-blue-400 dark:border-blue-500/30",
    MAINTENANCE: "bg-amber-50 text-amber-700 border-amber-200 dark:bg-amber-500/20 dark:text-amber-400 dark:border-amber-500/30",
  }
  return (
    <span className={`inline-flex rounded border px-1.5 py-0.5 text-[9px] font-bold tracking-wider ${styles[role]}`}>
      {role}
    </span>
  )
}

function StatusIndicator({ status }: { status: UserStatus }) {
  return (
    <span className={`flex items-center gap-1.5 text-xs ${status === "ACTIVE" ? "text-emerald-600 dark:text-emerald-400" : "text-slate-400 dark:text-white/30"}`}>
      <span className={`h-1.5 w-1.5 rounded-full ${status === "ACTIVE" ? "bg-emerald-500" : "bg-slate-300 dark:bg-white/20"}`} />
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
          <h1 className="text-xl font-bold text-slate-900 dark:text-white">Users</h1>
          <p className="mt-1 text-sm text-slate-500 dark:text-white/50">Manage access and roles across the network</p>
        </div>
        <button className="rounded-lg bg-emerald-500 px-4 py-2 text-sm font-medium text-white hover:bg-emerald-400 transition-colors">
          + Invite User
        </button>
      </div>

      {/* Stats pills */}
      <div className="mb-6 flex gap-3">
        {[
          { label: "Total", count: users.length, color: "text-slate-900 dark:text-white" },
          { label: "Admin", count: users.filter((u) => u.role === "ADMIN").length, color: "text-emerald-600 dark:text-emerald-400" },
          { label: "Operator", count: users.filter((u) => u.role === "OPERATOR").length, color: "text-blue-600 dark:text-blue-400" },
          { label: "Maintenance", count: users.filter((u) => u.role === "MAINTENANCE").length, color: "text-amber-600 dark:text-amber-400" },
        ].map((s) => (
          <div key={s.label} className="rounded-lg border border-slate-200 bg-white px-4 py-2 shadow-sm dark:border-white/10 dark:bg-slate-900 dark:shadow-none">
            <span className={`text-sm font-bold ${s.color}`}>{s.count}</span>
            <span className="ml-1.5 text-xs text-slate-400 dark:text-white/40">{s.label}</span>
          </div>
        ))}
      </div>

      {/* Table */}
      <div className="rounded-xl border border-slate-200 bg-white shadow-sm overflow-hidden dark:border-white/10 dark:bg-slate-900 dark:shadow-none">
        <div className="overflow-x-auto">
          <table className="w-full text-sm">
            <thead>
              <tr className="border-b border-slate-200 bg-slate-50 dark:border-white/10 dark:bg-white/5">
                {["User", "Role", "Assigned Stations", "Last Login", "Status", "Actions"].map((h) => (
                  <th key={h} className="px-4 py-3 text-left text-[10px] font-semibold uppercase tracking-wider text-slate-400 dark:text-white/40">{h}</th>
                ))}
              </tr>
            </thead>
            <tbody className="divide-y divide-slate-100 dark:divide-white/5">
              {users.map((user, idx) => (
                <tr key={user.id} className="hover:bg-slate-50 transition-colors dark:hover:bg-white/5">
                  {/* Avatar + Name + Email */}
                  <td className="px-4 py-3">
                    <div className="flex items-center gap-3">
                      <div className={`flex h-8 w-8 flex-shrink-0 items-center justify-center rounded-full ${avatarColors[idx % avatarColors.length]} text-xs font-bold text-white`}>
                        {user.initials}
                      </div>
                      <div>
                        <p className="font-medium text-slate-900 dark:text-white">{user.name}</p>
                        <p className="text-xs text-slate-400 dark:text-white/40">{user.email}</p>
                      </div>
                    </div>
                  </td>
                  {/* Role */}
                  <td className="px-4 py-3">
                    <RoleBadge role={user.role} />
                  </td>
                  {/* Assigned stations */}
                  <td className="px-4 py-3">
                    <span className="font-mono text-xs text-slate-500 dark:text-white/50">{user.assignedStations}</span>
                  </td>
                  {/* Last login */}
                  <td className="px-4 py-3">
                    <span className="font-mono text-xs text-slate-400 dark:text-white/40">{user.lastLogin}</span>
                  </td>
                  {/* Status */}
                  <td className="px-4 py-3">
                    <StatusIndicator status={user.status} />
                  </td>
                  {/* Actions */}
                  <td className="px-4 py-3">
                    <div className="flex gap-1.5">
                      <button className="rounded border border-slate-200 bg-white px-2.5 py-1 text-[10px] font-medium text-slate-600 hover:bg-slate-100 hover:text-slate-900 transition-colors dark:border-white/10 dark:bg-white/5 dark:text-white/60 dark:hover:bg-white/10 dark:hover:text-white">
                        Edit
                      </button>
                      <button className="rounded border border-red-200 bg-red-50 px-2.5 py-1 text-[10px] font-medium text-red-600 hover:bg-red-100 hover:text-red-700 transition-colors dark:border-red-500/20 dark:bg-red-500/5 dark:text-red-400/70 dark:hover:bg-red-500/10 dark:hover:text-red-400">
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
