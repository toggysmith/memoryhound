import React from "react"

export default function CardComponent({ children }) {
    return (
		<div class = "border-slate-300 bg-white shadow-slate-200 shadow-md border-1 rounded-lg">
			<div class = "border-b-1 border-slate-300 p-5 flex flex-col gap-4 align-middle">
                {children}
			</div>
		</div>
    )
}