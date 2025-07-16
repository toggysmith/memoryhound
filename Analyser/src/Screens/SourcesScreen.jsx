import React from "react";
import { WindowIcon } from "@heroicons/react/24/outline";

import ScreenContainer from "@Containers/ScreenContainer";
import CardComponent from "@Components/CardComponent";

function SourceCard({source}) {
	return (
		<CardComponent>
			<div class = "flex flex-row gap-4">
				<WindowIcon class = "size-6 text-slate-800" />
				<h2 class = "font-bold text-md text-slate-800 select-none">Process {source["process"]}</h2>
			</div>
			<div class = "overflow-x-auto rounded-md border-1 border-gray-200 shadow-sm">
				<table class = "w-full divide-y divide-gray-200">
					<thead class = "bg-gray-50 rounded-md">
						<tr>
							<th class = "w-1/5 p-4 text-left font-medium select-none">Executable</th>
							<th class = "w-1/5 p-4 text-left font-medium select-none">Parent Process</th>
							<th class = "w-3/5 p-4 text-left font-medium select-none">Threads</th>
						</tr>
					</thead>
					<tbody>
						<tr>
							<td class = "p-4 align-top">{source["executable"]}</td>
							<td class = "p-4 align-top">{source["parentProcess"]}</td>
							<td class = "p-4">
								<ul class = "list-disc ml-5">
									{source["threads"].map(function(thread, index) {
										return <li key = {index}>{thread}</li>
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

export default function SourcesScreen() {
	if (window.localStorage["trace"]) {
		const traceAsString = window.localStorage["trace"];
		const trace = traceAsString ? JSON.parse(traceAsString) : {};

		return (
			<ScreenContainer title = "Sources">
				<div class = "flex flex-col h-full flex-auto gap-10 overflow-x-hidden no-scrollbar overflow-scroll mx-10">
					<div/>
					{trace["sources"].map(function(source, index) {
						return <SourceCard source = {source} key = {index} />
					})}
					<div/>
				</div>
			</ScreenContainer>
		);
	} else {
		return <ScreenContainer title = "Sources" />
	}
};
