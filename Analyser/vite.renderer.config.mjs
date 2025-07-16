import { defineConfig } from "vite"; 
import tailwindcss from "@tailwindcss/vite";

import path from "path";

// https://vitejs.dev/config
export default defineConfig({
	plugins: [
		tailwindcss(),
	],
    resolve: {
        alias: {
            "@Components": path.resolve(__dirname, "./src/Components"),
            "@Containers": path.resolve(__dirname, "./src/Containers"),
            "@Screens": path.resolve(__dirname, "./src/Screens"),
        }
    }
});
