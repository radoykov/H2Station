"use client"

import { useState } from "react"
import { Input } from "@workspace/ui/components/input"
import { Label } from "@workspace/ui/components/label"

type FormState = "idle" | "loading" | "success" | "error"

export function ContactSection() {
  const [formState, setFormState] = useState<FormState>("idle")
  const [errorMessage, setErrorMessage] = useState("")

  async function handleSubmit(e: React.FormEvent<HTMLFormElement>) {
    e.preventDefault()
    setFormState("loading")
    setErrorMessage("")

    await new Promise((r) => setTimeout(r, 1200))

    setFormState("success")
  }

  const isDisabled = formState === "loading"

  return (
    <section className="border-y border-slate-200 bg-slate-50 px-6 py-24 dark:border-white/10 dark:bg-slate-900/50">
      <div className="mx-auto max-w-7xl">
        <div className="grid gap-16 lg:grid-cols-2 lg:gap-24">

          {/* Left column */}
          <div className="flex flex-col justify-center">
            <p className="mb-3 font-mono text-xs font-medium uppercase tracking-widest text-emerald-600 dark:text-emerald-400">
              Get in touch
            </p>
            <h2 className="text-4xl font-bold text-slate-900 dark:text-white">
              Ready to bring ARH² to your network?
            </h2>
            <p className="mt-4 text-base leading-relaxed text-slate-500 dark:text-white/50">
              Whether you're a station operator, fleet manager, or infrastructure developer — we'd love to hear
              from you. Fill out the form and our team will get back within 24 hours.
            </p>

            <ul className="mt-10 space-y-5">
              {/* Email */}
              <li className="flex items-center gap-4">
                <span className="inline-flex h-10 w-10 flex-shrink-0 items-center justify-center rounded-xl bg-emerald-100 text-emerald-600 dark:bg-emerald-500/10 dark:text-emerald-400">
                  <svg className="h-5 w-5" fill="none" viewBox="0 0 24 24" stroke="currentColor">
                    <path
                      strokeLinecap="round"
                      strokeLinejoin="round"
                      strokeWidth={1.5}
                      d="M3 8l7.89 5.26a2 2 0 002.22 0L21 8M5 19h14a2 2 0 002-2V7a2 2 0 00-2-2H5a2 2 0 00-2 2v10a2 2 0 002 2z"
                    />
                  </svg>
                </span>
                <span className="text-sm text-slate-700 dark:text-white/70">network@arh2.io</span>
              </li>

              {/* Location */}
              <li className="flex items-center gap-4">
                <span className="inline-flex h-10 w-10 flex-shrink-0 items-center justify-center rounded-xl bg-emerald-100 text-emerald-600 dark:bg-emerald-500/10 dark:text-emerald-400">
                  <svg className="h-5 w-5" fill="none" viewBox="0 0 24 24" stroke="currentColor">
                    <path
                      strokeLinecap="round"
                      strokeLinejoin="round"
                      strokeWidth={1.5}
                      d="M17.657 16.657L13.414 20.9a1.998 1.998 0 01-2.827 0l-4.244-4.243a8 8 0 1111.314 0z"
                    />
                    <path
                      strokeLinecap="round"
                      strokeLinejoin="round"
                      strokeWidth={1.5}
                      d="M15 11a3 3 0 11-6 0 3 3 0 016 0z"
                    />
                  </svg>
                </span>
                <span className="text-sm text-slate-700 dark:text-white/70">
                  Sofia, Bulgaria — with offices across Europe
                </span>
              </li>

              {/* Clock */}
              <li className="flex items-center gap-4">
                <span className="inline-flex h-10 w-10 flex-shrink-0 items-center justify-center rounded-xl bg-emerald-100 text-emerald-600 dark:bg-emerald-500/10 dark:text-emerald-400">
                  <svg className="h-5 w-5" fill="none" viewBox="0 0 24 24" stroke="currentColor">
                    <path
                      strokeLinecap="round"
                      strokeLinejoin="round"
                      strokeWidth={1.5}
                      d="M12 8v4l3 3m6-3a9 9 0 11-18 0 9 9 0 0118 0z"
                    />
                  </svg>
                </span>
                <span className="text-sm text-slate-700 dark:text-white/70">Response within 24 hours</span>
              </li>
            </ul>
          </div>

          {/* Right column — form card */}
          <div className="rounded-2xl border border-slate-200 bg-white p-8 shadow-sm dark:border-white/10 dark:bg-slate-900">
            {formState === "success" ? (
              <div className="flex h-full min-h-[320px] flex-col items-center justify-center text-center">
                <span className="inline-flex h-16 w-16 items-center justify-center rounded-full bg-emerald-100 text-emerald-600 dark:bg-emerald-500/10 dark:text-emerald-400">
                  <svg className="h-8 w-8" fill="none" viewBox="0 0 24 24" stroke="currentColor">
                    <path strokeLinecap="round" strokeLinejoin="round" strokeWidth={2} d="M5 13l4 4L19 7" />
                  </svg>
                </span>
                <h3 className="mt-5 text-xl font-semibold text-slate-900 dark:text-white">Message sent!</h3>
                <p className="mt-2 text-sm text-slate-500 dark:text-white/50">
                  We'll get back to you within 24 hours.
                </p>
              </div>
            ) : (
              <form onSubmit={handleSubmit} className="space-y-5">
                {/* Name + Email row */}
                <div className="grid gap-5 sm:grid-cols-2">
                  <div className="space-y-1.5">
                    <Label htmlFor="contact-name">Name</Label>
                    <Input
                      id="contact-name"
                      name="name"
                      type="text"
                      placeholder="Alex Radoykov"
                      required
                      disabled={isDisabled}
                    />
                  </div>
                  <div className="space-y-1.5">
                    <Label htmlFor="contact-email">Email</Label>
                    <Input
                      id="contact-email"
                      name="email"
                      type="email"
                      placeholder="alex@example.com"
                      required
                      disabled={isDisabled}
                    />
                  </div>
                </div>

                {/* Company */}
                <div className="space-y-1.5">
                  <Label htmlFor="contact-company">
                    Company{" "}
                    <span className="font-normal text-slate-400 dark:text-white/30">(optional)</span>
                  </Label>
                  <Input
                    id="contact-company"
                    name="company"
                    type="text"
                    placeholder="Acme H₂ Energy"
                    disabled={isDisabled}
                  />
                </div>

                {/* Subject */}
                <div className="space-y-1.5">
                  <Label htmlFor="contact-subject">Subject</Label>
                  <select
                    id="contact-subject"
                    name="subject"
                    disabled={isDisabled}
                    className="flex h-9 w-full min-w-0 rounded-md border border-input bg-transparent px-3 py-1 text-base text-slate-900 shadow-sm outline-none transition-[color,box-shadow] focus-visible:border-ring focus-visible:ring-[3px] focus-visible:ring-ring/50 disabled:pointer-events-none disabled:cursor-not-allowed disabled:opacity-50 sm:text-sm dark:text-white"
                  >
                    <option value="deploy">I want to deploy a station</option>
                    <option value="partnership">Partnership inquiry</option>
                    <option value="support">Technical support</option>
                    <option value="pricing">Pricing &amp; plans</option>
                    <option value="other">Other</option>
                  </select>
                </div>

                {/* Message */}
                <div className="space-y-1.5">
                  <Label htmlFor="contact-message">Message</Label>
                  <textarea
                    id="contact-message"
                    name="message"
                    rows={4}
                    required
                    disabled={isDisabled}
                    placeholder="Tell us about your project or question…"
                    className="flex w-full min-w-0 rounded-md border border-input bg-transparent px-3 py-2 text-base text-slate-900 shadow-sm outline-none transition-[color,box-shadow] placeholder:text-muted-foreground focus-visible:border-ring focus-visible:ring-[3px] focus-visible:ring-ring/50 disabled:pointer-events-none disabled:cursor-not-allowed disabled:opacity-50 sm:text-sm dark:text-white"
                  />
                </div>

                {/* Error message */}
                {formState === "error" && errorMessage && (
                  <p className="text-sm text-red-600 dark:text-red-400">{errorMessage}</p>
                )}

                {/* Submit */}
                <button
                  type="submit"
                  disabled={isDisabled}
                  className="inline-flex w-full items-center justify-center gap-2 rounded-lg bg-emerald-500 px-6 py-3 text-sm font-semibold text-white transition-colors hover:bg-emerald-400 disabled:cursor-not-allowed disabled:opacity-60 sm:w-auto"
                >
                  {formState === "loading" ? (
                    <>
                      <svg
                        className="h-4 w-4 animate-spin"
                        fill="none"
                        viewBox="0 0 24 24"
                      >
                        <circle
                          className="opacity-25"
                          cx="12"
                          cy="12"
                          r="10"
                          stroke="currentColor"
                          strokeWidth="4"
                        />
                        <path
                          className="opacity-75"
                          fill="currentColor"
                          d="M4 12a8 8 0 018-8V0C5.373 0 0 5.373 0 12h4z"
                        />
                      </svg>
                      Sending…
                    </>
                  ) : (
                    <>Send message →</>
                  )}
                </button>
              </form>
            )}
          </div>
        </div>
      </div>
    </section>
  )
}
