import React from "react";
import { ListBulletIcon } from "@heroicons/react/24/outline";

import ScreenContainer from "@Containers/ScreenContainer";
import CardComponent from "@Components/CardComponent";
import TopBarComponent from "@Components/TopBarComponent";

function OperationCard({operation}) {
	return (
		<CardComponent>
			<div class = "flex flex-row gap-4">
				<ListBulletIcon class = "size-6 text-slate-800" />
				<h2 class = "font-bold text-md text-slate-800 select-none">Process </h2>
			</div>
			<div class = "overflow-x-auto rounded-md border-1 border-gray-200 shadow-sm">
				<table class = "w-full divide-y divide-gray-200">
					<thead class = "bg-gray-50 rounded-md">
						<tr>
							<th class = "w-2/12 p-4 text-left font-medium select-none">UNIX Timestamp (ns)</th>
							<th class = "w-1/12 p-4 text-left font-medium select-none">Process</th>
							<th class = "w-2/12 p-4 text-left font-medium select-none">Thread</th>
							<th class = "w-1/5 p-4 text-left font-medium select-none">Type</th>
							<th class = "w-1/5 p-4 text-left font-medium select-none">Memory Allocated</th>
						</tr>
					</thead>
					<tbody>
						<tr>
							<td class = "p-4 align-top">{operation["timestamp"]}</td>
							<td class = "p-4 align-top">{operation["process"]}</td>
							<td class = "p-4 align-top">{operation["thread"]}</td>
							<td class = "p-4 align-top">{operation["type"]}</td>
							<td class = "p-4 align-top">{operation["memoryAllocated"]} B</td>
						</tr>
					</tbody>
				</table>
			</div>
		</CardComponent>
	);
}

export default function IndividualOperationsScreen() {
	if (window.localStorage["trace"]) {
		const traceAsString = window.localStorage["trace"];
		const trace = traceAsString ? JSON.parse(traceAsString) : {};

		return (
			<ScreenContainer title = "Memory">
        <TopBarComponent selected = "Individual Operations" />
				<div class = "flex flex-col h-full flex-auto gap-10 overflow-x-hidden no-scrollbar overflow-scroll mx-10">
					<div/>
					{trace["operations"].map(function(operation, index) {
						return <OperationCard operation = {operation} key = {index} />
					})}
					<div/>
				</div>
			</ScreenContainer>
		)
	} else {
		return (
			<ScreenContainer title = "Memory"/>
		);
	}
};
