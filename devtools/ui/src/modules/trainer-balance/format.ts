/** Display helpers shared by the explorer's components. */

/** A gap or offset with its sign: +3, 0, -2. */
export const signed = (value: number): string => (value > 0 ? `+${value}` : `${value}`)

/** The colour class of a gap: above, below or even. */
export const tone = (gap: number): string => (gap > 0 ? "above" : gap < 0 ? "below" : "even")

/** A lowercase, hyphenated test id fragment: "Sevii Masters" → "sevii-masters". */
export const slug = (text: string): string => text.toLowerCase().replaceAll(" ", "-")

/**
 * Shows the model's value in a number field after its setter ran, so a clamped or rejected entry
 * never lingers. While typing, a blank or partial entry (no number yet) is left alone; `always`
 * (on change) writes the model value back regardless.
 */
export const reflect = (input: HTMLInputElement, value: number, always = false): void => {
  if (always || (input.value !== "" && input.valueAsNumber !== value)) input.value = String(value)
}
