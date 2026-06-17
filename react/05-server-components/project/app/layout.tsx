import type { Metadata } from 'next'

export const metadata: Metadata = {
  title: 'Module 05: Server Components',
  description: 'Learning Next.js Server Components',
}

// TODO: Implement root layout with:
// - HTML and body tags
// - Navigation header with links
// - Children rendered in main content area

export default function RootLayout({
  children,
}: {
  children: React.ReactNode
}) {
  return (
    <html lang="en">
      <body>
        {/* TODO: Add navigation header */}
        {children}
        {/* TODO: Add footer */}
      </body>
    </html>
  )
}
