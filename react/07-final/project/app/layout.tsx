import type { Metadata } from 'next'

export const metadata: Metadata = {
  title: 'SaaS Dashboard',
  description: 'Final module project',
}

// TODO: Implement root layout with:
// - Global styles
// - Font importing
// - Children rendering

export default function RootLayout({
  children,
}: {
  children: React.ReactNode
}) {
  return (
    <html lang="en">
      <body>
        {children}
      </body>
    </html>
  )
}
