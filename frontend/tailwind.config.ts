/** @type {import('tailwindcss').Config} */
export default {
  content: [
    "./index.html",
    "./src/**/*.{js,ts,jsx,tsx}",
  ],
  theme: {
    extend: {
      colors: {
        bgPrimary: 'var(--bg-primary)',
        bgCard: 'var(--bg-card)',
        online: 'var(--color-online)',
        offline: 'var(--color-offline)',
        warning: 'var(--color-warning)',
        accent: 'var(--color-accent)',
        textPrimary: 'var(--text-primary)',
        textMuted: 'var(--text-muted)'
      },
      fontFamily: {
        sans: ['"IBM Plex Sans"', 'sans-serif'],
        mono: ['"IBM Plex Mono"', 'monospace']
      }
    },
  },
  plugins: [],
}
