import React from "react";
import { useState } from "react";

import ScreenContainer from "@Containers/ScreenContainer";
import CardComponent from "@Components/CardComponent";

import { FolderPlusIcon, FolderMinusIcon } from "@heroicons/react/24/outline"

function Summary() {
	return (
		<CardComponent>
			<p><strong>Number of Processes:</strong> {JSON.parse(window.localStorage["trace"])["sources"].length}</p>
		</CardComponent>
	)
}

export default function SummaryScreen() {
	const [isTraceAvailable, setIsTraceAvailable] = useState(!(window.localStorage.getItem("trace") == null | window.localStorage.getItem("trace")))

	async function openTraceFiles() {
		const trace = await window.electronAPI.openTrace();

		if (trace) {
			window.localStorage.setItem("trace", trace);
			setIsTraceAvailable(true);
		} else {
			setIsTraceAvailable(false);
		}
	}

	function clearTrace() {
		window.localStorage.removeItem("trace");
		setIsTraceAvailable(false)
	}

	return (
		<ScreenContainer title = "Summary">
			<div class = "p-10">
				{isTraceAvailable ? <Summary /> : <h1 class = "text-xl text-slate-800 font-bold">Nothing to show yet...</h1>}
				<div class = "flex flex-row gap-10">
					<div onClick = {openTraceFiles} class = "flex flex-col gap-4 items-center justify-center hover:bg-slate-200 size-80 border-slate-300 hover:border-slate-500 border-2 border-dashed rounded-2xl mt-10">
						<FolderPlusIcon class = "size-10 text-slate-500" />
						<p class = "font-medium text-slate-500 select-none">Load new trace</p>
					</div>
					{
						isTraceAvailable ? 
						<div onClick = {clearTrace} class = "flex flex-col gap-4 items-center justify-center hover:bg-red-100 bg-red-50 size-80 border-red-300 hover:border-red-400 border-2 border-dashed rounded-2xl mt-10">
							<FolderMinusIcon class = "size-10 text-red-500" />
							<p class = "font-medium text-red-500 select-none">Delete existing trace</p>
						</div> : null
					}
				</div>
			</div>
		</ScreenContainer>
	);
};
