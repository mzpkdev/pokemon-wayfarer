import "@fontsource-variable/bitter/wght.css"
import "@fontsource-variable/bitter/wght-italic.css"
import "@fontsource-variable/pixelify-sans/wght.css"
import "@fontsource/silkscreen/400.css"
import "@fontsource/ibm-plex-mono/400.css"
import "@fontsource/ibm-plex-mono/500.css"
import { mount } from "svelte"

import App from "./App.svelte"
import "./styles.css"

mount(App, { target: document.getElementById("app")! })
