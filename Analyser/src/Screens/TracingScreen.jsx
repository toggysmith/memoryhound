import React from "react";
import { MapIcon} from "@heroicons/react/24/outline";

import ScreenContainer from "@Containers/ScreenContainer";
import CardComponent from "@Components/CardComponent";

function TraceCard({operation}) {
	return (
		<CardComponent>
			<div class = "flex flex-row gap-4">
				<MapIcon class = "size-6 text-slate-800" />
				<h2 class = "font-bold text-md text-slate-800 select-none">Trace</h2>
			</div>
			<div class = "overflow-x-auto rounded-md border-1 border-gray-200 shadow-sm">
				<table class = "w-full divide-y divide-gray-200">
					<thead class = "bg-gray-50 rounded-md">
						<tr>
							<th class = "w-1/6 p-4 text-left font-medium select-none">UNIX Timestamp (ns)</th>
							<th class = "w-1/6 p-4 text-left font-medium select-none">Type</th>
							<th class = "w-1/6 p-4 text-left font-medium select-none">Process</th>
							<th class = "w-1/6 p-4 text-left font-medium select-none">Executable</th>
							<th class = "w-2/6 p-4 text-left font-medium select-none">Backtrace</th>
						</tr>
					</thead>
					<tbody>
						<tr>
							<td class = "p-4 align-top">{operation["timestamp"]}</td>
							<td class = "p-4 align-top">{operation["type"]}</td>
							<td class = "p-4 align-top">{operation["process"]}</td>
							<td class = "p-4 align-top">{operation["executable"]}</td>
							<td class = "p-4">
								<ul class = "list-disc ml-5">
									{operation["readableBacktrace"].map(function(func, index) {
										return <li key = {index}>{func}</li>
									})}
								</ul>
							</td>
						</tr>
					</tbody>
				</table>
			</div>
		</CardComponent>
	);
}

export default function TracingScreen() {
	if (window.localStorage["trace"]) {
		const traceAsString = window.localStorage["trace"];
		const trace = traceAsString ? JSON.parse(traceAsString) : {};

		return (
			<ScreenContainer title = "Tracing">
				<div class = "flex flex-col h-full flex-auto gap-10 overflow-x-hidden no-scrollbar overflow-scroll mx-10">
					<div/>
					{trace["operations"].map(function(operation, index) {
						return <TraceCard operation = {operation} key = {index} />
					})}
					<div/>
				</div>
			</ScreenContainer>
		);
	} else {
		return <ScreenContainer title = "Tracing" />
	}
};