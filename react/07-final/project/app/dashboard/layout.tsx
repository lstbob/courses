// TODO: Dashboard layout
// - Sidebar navigation
// - Header with user info and logout
// - Main content area
// Server Component (children can be client components)

export default function DashboardLayout({ children }: { children: React.ReactNode }) {
  return (
    <div>
      {/* TODO: Sidebar */}
      {/* TODO: Header */}
      {children}
    </div>
  )
}
