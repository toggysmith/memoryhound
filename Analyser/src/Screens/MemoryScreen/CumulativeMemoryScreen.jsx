import React from "react";
import { ResponsiveLine } from "@nivo/line";

import ScreenContainer from "@Containers/ScreenContainer";
import CardComponent from "@Components/CardComponent";
import TopBarComponent from "@Components/TopBarComponent";

function buildData() {
    // Get the trace.
    const traceAsString = window.localStorage["trace"];
    const trace = traceAsString ? JSON.parse(traceAsString) : {};

    // Do it for all processes for now.
    let data = []

    for (const operation of trace["operations"]) {
        data.push({
          "x": operation["timestamp"],
          "y": operation["cumulativeMemoryAllocated"],
        })
    }

    return data
}

function OverallMemoryUsageLineChart() {
  const x = buildData();

  const data = [
    {
      "id": "All processes",
      "color": "hsl(243, 75%, 59%)",
      "data": x,
    }
  ]

	return (
		<div class = "w-full h-200">
		<ResponsiveLine
        colors={{ datum: 'color'}}
				data={data}
				margin={{ top: 50, right: 110, bottom: 50, left: 60 }}
				xScale={{ type: 'point' }}
				yScale={{
					type: 'linear',
					min: 'auto',
					max: 'auto',
					stacked: true,
					reverse: false
				}}
				yFormat=" >-.2f"
				axisTop={null}
				axisRight={null}
				axisBottom={{
					tickSize: 5,
					tickPadding: 5,
					tickRotation: 0,
					legend: 'Timestamp',
					legendOffset: 36,
					legendPosition: 'middle',
					truncateTickAt: 0
				}}
				axisLeft={{
					tickSize: 5,
					tickPadding: 5,
					tickRotation: 0,
					legend: 'Cumulative Memory (Bytes)',
					legendOffset: -40,
					legendPosition: 'middle',
					truncateTickAt: 0
				}}
				pointSize={10}
				pointColor={{ theme: 'background' }}
				pointBorderWidth={2}
				pointBorderColor={{ from: 'serieColor' }}
				pointLabel="data.yFormatted"
				pointLabelYOffset={-12}
				enableTouchCrosshair={true}
				useMesh={true}
				legends={[
					{
						anchor: 'bottom-right',
						direction: 'column',
						justify: false,
						translateX: 100,
						translateY: 0,
						itemsSpacing: 0,
						itemDirection: 'left-to-right',
						itemWidth: 80,
						itemHeight: 20,
						itemOpacity: 0.75,
						symbolSize: 12,
						symbolShape: 'circle',
						symbolBorderColor: 'rgba(0, 0, 0, .5)',
						effects: [
							{
								on: 'hover',
								style: {
									itemBackground: 'rgba(0, 0, 0, .03)',
                            itemOpacity: 1
                        }
                    }
                ]
            }
        ]}
		/>
</div>
	)
}

export default function CumulativeMemoryScreen() {
	if (window.localStorage["trace"]) {
		return (
			<ScreenContainer title = "Memory">
				<TopBarComponent selected = "Cumulative Memory" />
				<div class = "m-10 min-w-0 min-h-0">
					<CardComponent>
						<OverallMemoryUsageLineChart/>
					</CardComponent>
					<div class = "h-10" />
				</div>
			</ScreenContainer>
		)
	} else {
		return (
			<ScreenContainer title = "Memory"/>
		);
	}
};
